# Caracal vector-arith op timing: the ~13-cycle lifecycle

Config: `MegaBoomV4VectorWideConfig`, VLEN=256. Measured 2026-09-10 from
`sims/vcs/output/chipyard.harness.TestHarness.MegaBoomV4VectorWideConfig`
(bobtail perf kernels) plus an `EXTRA_SIM_FLAGS="+verbose +vecTrace=1"` re-run of
`axpy_bare`.

Subject: one single-member vector-arith op — axpy's `vfmacc.vf v24, fa0, v25`
(`maxbeats=1`, `dst_nm=1`, LMUL=1, e64 so VL=4).

The CII relay is **combinational** in this build: `tt_cii.sv` instantiates
`tt_cii_channel` overriding only `DEPTH`, so `CRD_REQ_DELAY` and
`CRD_RETURN_DELAY` keep their default of 0. Every cycle below is therefore a
Chisel-host or wrapper flop, not a channel delay.

The bound wrapper is `generators/boom/src/main/sv/v4/vpu/tt_vpu_cii_wrapper_pipelined_top.sv`
(**not** `tt_vpu_cii_wrapper_top.sv` — see the `addPath` in
`generators/boom/src/main/scala/v4/vec/generated/cii/VecCiiHost.scala:168`).

## Timing table

| cyc | where | what happens |
|---|---|---|
| 0 | `VecCiiIssue` | `IQ_V_ALU` grants the uop; captured into the `s1_*` register (`VecCiiIssue.scala:78-81`) |
| 1 | relay → wrapper | `s1_valid` drives `iss_valid`; combinational relay, so it pushes `u_iss_fifo` this cycle |
| 2 | `tt_cii_fifo` | `wr_ptr` advances, `empty` drops → `fetch_iss_pop` asserts |
| 3 | S_FETCH | FIFO is **non-FWFT** — `iss_pop_r` high, `pop_data` valid only now |
| 4 | S_FETCH | `f_valid` captures the op (`[vpu] FETCH->DEC`) |
| 5 | S_DEC | `d_valid`; `u_decode_stage_id` decodes once into `op_dec_s`, carried as data from here on (`[vpu] DEC->REQ`) |
| 6 | S_REQ | `q_valid`; `req_send` is combinational off it, so `cii_intf.req_valid` goes out the same cycle (`[vpu] req`) |
| 7 | `VecCiiOperandServer` | `srcReadLatency=1` — the VRF read returns `dat` this cycle; `q_sent`→1 so `REQ_DRAIN_valid` rises |
| 8 | S_DRAIN | `n_valid`; dat FIFO non-empty → `dat_pop` |
| 9 | S_DRAIN | `dat_fifo_valid`/`dat_beat` — operands land in `stg_p0/p1/p2` (`[vpu] dat`) |
| 10 | S_DRAIN→S_EX | `n_rcvd >= max_src_beats` → `DRAIN_EX_valid` → `drain_fire` = `u_ex_stage_id` accept (`[vpu] DRAIN->EX`, `id`, `iter`) |
| 11–12 | tt_vec | the FMA itself — **measured**: every axpy op prints `res2c`, i.e. result 2 cycles after dispatch |
| 12 | S_WB | `wb_result_valid` → `EX_WB_valid` → `cii_intf.wb_valid` (combinational, given a WB credit); this is also `x_retire`, freeing S_EX |
| 13 | `VecCiiWriteback` | no registers in that module — drives the VRF write port directly; the write becomes visible to a reader next cycle |
| 14 | `VecCiiComplete` → ROB | `group_done` → `rob.io.vec_clr_bsy` → ROB clears busy, commits the following cycle |

### Provenance / confidence

Directly measured: the endpoints (12–13c commit-to-commit retire gap, from the
whisper-cosim `<cycle>` trace) and the datapath (`res2c` = 2c, from the
`[vpu]` trace). Read off the RTL: the relay delay (0), `srcReadLatency` (1), the
non-FWFT FIFO, and every stage-register boundary.

The walk totals ~14 boundary crossings against a measured 12–13c commit-to-commit
interval, and the two reconcile: rows 0–3 happen *before* `[vpu] FETCH->DEC`, and
rows 4→13 are the wrapper itself. The derived cycle clock (see the measured
section below) puts `fetch->wb` at **9.0 cycles** mean over all 256 ops, which is
exactly rows 4→13 of this table — so the split is confirmed, not assumed, from
`FETCH->DEC` onward. `fetch->accept` measures 6.0 (rows 4→10) and `accept->wb`
3.0 (rows 10→13).

Rows 0–3 (issue register, relay, non-FWFT FIFO) remain a register count read off
the RTL rather than a measurement — they fall inside the starvation gap, where
the wrapper has no op to trace.

## Shape of the cost

Of ~13 cycles, **2 are arithmetic**:

- ~4 cycles getting the instruction from the issue grant into the wrapper's
  first stage (issue register + combinational relay + non-FWFT FIFO)
- ~6 walking the six stage registers and making the operand round trip out to
  the host VRF and back
- 2 in tt_vec
- ~2 returning the result through the writeback path to a ROB commit

Two consequences:

- **Cycles 4–10 (S_FETCH…S_DRAIN) can overlap the previous op.** They are
  independent registers and the wrapper is built to prefetch op N+1's operands
  while op N sits in S_EX. This is why `vmin.vv` retires ≤2c after its
  predecessor 48% of the time (`vsll.vi` 40%, `vfadd.vv` 25%, `vfsub.vv` 23%):
  when the next op is already in S_DRAIN with operands in hand, only the
  S_EX→commit tail remains. **There is no 13-cycle throughput floor.**
- **On a dependent chain none of that overlap is available**, because the
  consumer cannot issue until the producer's VRF write lands at cycle 13. axpy
  is the pure case: `vfmacc.vf v24,fa0,v25` reads v24 as old-dest and v24 comes
  from the `vle64.v` of the same iteration, so 0% of its ops retire in ≤2c and
  it pays the whole chain 256 times. All 256 ops reuse CII tag 0 (of 16
  available), i.e. never more than one op in flight.

Separately, `DRAIN_EX_valid` carries `&& (!x_valid || x_retire)`: the next op
cannot reach tt_id until the current op's final writeback beat has fired. The
RTL states the reason — tt_id releases an op once it has *dispatched* its last
iteration while results still trail 1–3c inside tt_vec, so overlap would let a
short op's result pass a long one's, and both the host's per-tag completion
tracking and the wrapper's per-lqid tables assume in-order completion. This caps
tt_vec occupancy at one op; it is not what costs the 13c on a dependent chain.

## MEASURED RESOLUTION: the VPU is not the bottleneck

Measured 2026-09-10 over the whole `axpy_bare` vector loop (5907 cycles, 256
iterations = **23.1 cyc/iteration**) using a cycle clock derived from the
trace itself (`[vec] VecBusyTable read` is level-triggered and fires exactly 8x
per cycle: 151,696 lines / 8 = 18,962 cycles, matching the run's last cosim
cycle; a derived `[vpu] WB result` cycle matched the corresponding `vfmacc`
commit cycle exactly).

| | cycles | share |
|---|---|---|
| VPU wrapper BUSY (`fetch`..`wb`), 256 ops | 2560 | **43.3%** |
| VPU wrapper IDLE / starved | 3347 | **56.7%** |

Per op: `fetch->wb` **9.0** cycles (`fetch->accept` 6.0 = the operand round
trip, `accept->wb` 3.0). Mean `wb -> next fetch` = **13.1 cycles of dead time**.

Attribution of those 3347 idle cycles (a cycle may show several signals):

| signal | share of idle cycles |
|---|---|
| `dis_stall` | 57.0% |
| `ld_fire` | 32.2% |
| `st_blocked` | 29.3% |
| `ld_resp` | 27.6% |
| `ld_refused` (drain-order) | 23.5% |
| `lcb_place` | 23.5% |
| `st_fire` | 23.1% |
| `agen` | 15.5% |
| `grp_wake` | 9.7% |
| **no vector-LSU event at all** | **9.5%** |

The starvation is the vector LSU, end to end. The D$ is not the limit: load
fires occupy 20.3% of loop cycles and store fires 13.2%.

**The serializer** is one-unit-stride-memory-op-at-a-time admission.
`ldStreamerBusy` (`VecLsu.scala:487`) is set at admission and cleared only on
`ld_msk.io.done`, so a single US load owns the streamer for its entire walk;
`lcbWalkBusy` is a second such gate. Two loads and one store per iteration each
serialize through admission -> walk -> drain (~13 cycles total), and only then
does the 9-cycle `vfmacc` run, alone. Nothing overlaps.

The drain-order gate (`ldWinnerDrainNext`) is visibly refusing loads on 787 of
those idle cycles but is **not** the binding term: `+vec_no_drain_gate=1` on the
same binary and simv gives **18961 cycles vs 18961** — exactly zero difference,
because the streamer/LCB one-at-a-time gate binds instead. It also exists to
prevent a real LCB deadlock, so it should not be removed on performance grounds.

**Dispatch stalling 56% of cycles is a symptom, not the cause.** The front end
fills the 16-entry unit-stride queues with runahead reservations the serialized
load path cannot consume. All 3311 `dis_stall` lines read
`vec_alloc_ok=1 vl_alloc_ok=1 vlsu_dis_ok=0`, and `resv_deny` is 4480x
`queue=3` = `ld_US_ADDR_Q` (enum at `VecBundles.scala:173`). `pvl_busy` is an
issue-queue wait (`VecIssueSlot.scala:226`), not a rename stall, so the
`vsetvli` does not throttle the front end either.

## Levers, in evidence order

1. **More than one unit-stride load in flight.** That is the 13.1 idle cycles
   per iteration, and it is the only lever that attacks them.
2. **The store path** — `st_blocked` on 29% of idle cycles. The store write pass
   is post-commit, lane-0-only and range-serialized.
3. **Only then the 9-cycle vfmacc round trip.** Worth at most 9/23 of the loop,
   and pointless while the VPU is starved 57% of the time.

Capacity is *not* a lever: five separate queue/register depth increases on the
older `axpy-vector` produced five nulls, including a provably stall-impossible
depth that drove `resv_deny` to zero with cycles unchanged.

## Reproducing

```bash
# 1. region IPC + cycle attribution over all 7 passing kernels
cd tests/riscv-vectorized-benchmark-suite/bobtail
OD=../../../sims/vcs/output/chipyard.harness.TestHarness.MegaBoomV4VectorWideConfig
for b in axpy matmul spmv jacobi2d pathfinder streamcluster canneal; do
  ln -sfn "$(cd $OD && pwd)/${b}_bare.log" ${b}_cosim.trace
done
NM=<chipyard>/.conda-env/riscv-tools/bin/riscv64-unknown-elf-nm \
  <chipyard>/.conda-env/bin/python3 profile_perf.py
# -> profile_perf/ipc_results.json, plus stall_attr.json / cond_gap.json

# 2. the [vpu] stage trace (lands in the .out, on stderr, untimestamped)
podman exec cy bash -lc 'set -o pipefail; \
  source /opt/conda/etc/profile.d/conda.sh && source /root/my-chipyard/env.sh && \
  cd /root/my-chipyard/sims/vcs && USE_IMAGE_WHISPER=1 make \
    CONFIG=MegaBoomV4VectorWideConfig run-binary-debug-hex \
    BINARY=/root/my-chipyard/tests/riscv-vectorized-benchmark-suite/bobtail/axpy_bare.elf \
    EXTRA_SIM_FLAGS="+verbose +vecTrace=1"'
```
