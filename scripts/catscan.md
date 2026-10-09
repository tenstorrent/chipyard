# catscan for CPU pipeline tracing

This doc covers four things:

- how catscan works;
- what trace a CPU has to produce;
- how that trace is converted into something catscan can load;
- how to add the same tracing to any CPU design.

The worked example throughout is the Caracal BOOM v4 core in this chipyard.

## 1. How catscan works

catscan is a terminal UI for browsing **event streams** (`.es` files). The file format comes from the sister library `perf_streams`, which is installed in `catscan/.venv`.

### Event stream model

An event stream is a binary protobuf file made of three kinds of things:

| Concept | Meaning |
|---|---|
| **Event type** | A named kind of event, declared once with `define_event(name, description)`. Examples: `fetch`, `issue`, `retire`. |
| **Data field** | A named value attached to events, declared once with `define_data(name, description)`. Examples: `program_counter`, `rob_idx`, `disasm`. |
| **Event** | One occurrence of an event type at a timestamp, carrying a dict of data values: `post_event(type, time, {field: value}, transaction=tx)`. |
| **Transaction** (extension) | A span with a begin and an end time that groups related events. Example: all the stages one instruction goes through. Created with `begin_transaction(time)` and `end_transaction(tx, time)`. |

Timestamps are integers. Pipeline traces use **1 cycle = 1000** (picoseconds at 1 GHz), and catscan is started with `--period 1000` so it shows whole cycles. Without a period, catscan crashes with a ZeroDivisionError.

### Views

catscan opens with one view:

| View | Rows | Use |
|---|---|---|
| `--view transactions` | One row per transaction, i.e. per instruction. Each row shows the letters for the stages it passes through. | Follow one instruction down the pipe. Compare instructions. |
| `--view resource` | One row per **event type**, i.e. per pipeline stage. Instructions show up as marks on the stage rows. | See stage occupancy and bubbles: which stage is busy in which cycle. |

Important options:

- `-e <glob>`: which event types to load. Only selected types are loaded, so use `-e '*'` to load everything.
- `--tx-start fetch --tx-end 'retire*'`: which events open and close a transaction row.
- `--tx-name disasm`: which data field labels each row.
- `--static-abbrev name=X`: the letter drawn for an event type.
- `--value-string-abbrev '.*:op'`: draw a data field's value (here the mnemonic) instead of a letter.
- `--hex field`: show a data field in hex.
- `@file.cfg`: read options from a file, one per line.

### Keys

| Key | Action |
|---|---|
| `h` `j` `k` `l` / arrows | Move |
| `+` / `-` | Zoom in / out |
| `==` | Zoom the focused row to fit |
| `e` | Expand or condense rows. Expanded mode shows one letter per event. |
| `Enter`, then `h` / `l` | Select an event, then step to the previous or next event in the row. The sidebar shows all its data. |
| `/text` `Enter`, then `n` / `N` | Search, then next / previous match. A search greys out everything that isn't a match; `:clear search` brings the colours back. |
| `t` / `T` | Highlight the selected event's transaction / its whole family |
| `:help` or `?` | Help |
| `ZZ` or `:q` | Quit |

## 2. End-to-end flow (BOOM example)

```
RTL printf "O3PV <stage> <cycle> <id> ..."      (WithBoomPipeViewPrintf config)
        │  simulation (+verbose)
        ▼
<test>.out  (text log)
        │  scripts/boom_pipeview_to_es.py
        ▼
<test>.es   (perf_streams protobuf, with transactions)
        │  catscan @scripts/boom_pipeview.cfg  /  @scripts/boom_pipeview_stages.cfg
        ▼
TUI
```

```bash
# 1. build a config that includes WithBoomPipeViewPrintf, e.g. MegaBoomV4VectorWidePipeViewConfig
# 2. run the simv with +verbose (and +vecTrace=1 for vector-unit detail) -> <test>.out
# 3. convert
catscan/.venv/bin/python scripts/boom_pipeview_to_es.py <test>.out -o <test>.es
# 4. view: one row per instruction
catscan/.venv/bin/catscan @scripts/boom_pipeview.cfg <test>.es
#    or one row per stage
catscan/.venv/bin/catscan @scripts/boom_pipeview_stages.cfg <test>.es
```

## 3. The trace the CPU must produce

### Line format

Each stage event is one text line that starts with a fixed tag, so it can be pulled out of any other simulator output:

```
O3PV <stage> <cycle> <key> [extra fields...]
```

| Stage | Key | Extra fields | Where it fires in BOOM |
|---|---|---|---|
| `fetch` | seq | `0x<pc> 0x<inst> <disasm>` | Fetch buffer, when the instruction is written (`ifu/fetch-buffer.scala`) |
| `decode` | seq | | First cycle the decode slot holds it |
| `rename` | seq | | `dec_fire` |
| `dispatch` | seq | `<rob_idx>` | ROB enqueue. **This binds seq to rob_idx.** |
| `issue` | rob_idx | | Integer / memory / FP / vector issue-queue grant |
| `cii_send` / `cii_opreq` / `cii_wb` | rob_idx | | Vector coprocessor (CII): sent, operands requested, written back |
| `complete` | rob_idx | | Writeback / ROB busy-clear |
| `retire` | rob_idx | | ROB commit |
| `cyc` | (cycle only) | | Once per cycle. Used to time-stamp lines that carry no cycle of their own (the `[vec]` trace). |

The **cycle** must come from one free-running counter shared by every printf; BOOM uses `debug_tsc_reg`.

### The instruction identity rule

This is the one design decision that matters. Every line has to be traceable back to one dynamic instruction.

- Assign a **unique sequence number at fetch**. BOOM adds `debug_seq`, which counts up per fetched instruction, including ones on the wrong path.
- Front-end stages print the seq.
- Back-end stages use the ROB index, because it is in every back-end bundle already. Printing `rob_idx` and relying on the `dispatch` line to map rob_idx back to seq avoids carrying an extra 32-bit field through every issue queue and functional unit.
- ROB indices get reused. The converter therefore treats a rob_idx as belonging to the most recently dispatched seq until that seq retires.
- An instruction that is fetched but never retires was squashed. The converter closes its row with a `retire_squashed` event, or drops it if you pass `--drop-squashed`.

### Disassembly

The fetch line prints `DASM(%x)`. Piping the sim's stderr through `spike-dasm` replaces that with readable text. If that didn't happen, the converter falls back to disassembling with capstone (RISCV64 + compressed).

## 4. How the converter works (`scripts/boom_pipeview_to_es.py`)

1. **Parse.** It matches `O3PV\s+(\w+)\s+(\d+)\s+(\d+)(.*)`. The `\s+` is needed because printf `%d` pads numbers with spaces. Records are sorted by cycle. Within a cycle, `dispatch` is processed last, so an old ROB occupant's retire is attributed before a new instruction reuses that index.
2. **Build instructions.**
   - `fetch` creates an instruction keyed by seq.
   - `decode` and `rename` attach by seq, first occurrence only.
   - `dispatch` records the rob_idx and points `rob[rob_idx]` at the instruction.
   - Back-end events look up `rob[key]`. `retire` frees that slot.
   - Each instruction's events are then sorted by (cycle, stage order).
3. **Derive durations.** Between two consecutive point events the instruction is in a *state*:

   | After | State |
   |---|---|
   | fetch | fb |
   | decode | dec |
   | rename | ren |
   | dispatch | iq |
   | issue | exe |
   | cii_send | vpu_q |
   | cii_opreq | vpu_exe |
   | cii_wb | vpu_wb |
   | complete | rob |

   Each event gets a `cycles_in_stage` field. Each instruction gets a `stage_cycles` summary such as `fb:2 dec:0 ren:1 iq:159 exe:1 ... total:196`.
4. **Fill events.** Unless you pass `--no-fill`, it emits an `in_<state>` event for **every cycle** an instruction sits in a state. That turns the empty grey gaps into visible lowercase letters (`q` = waiting in the issue queue, and so on), which is what makes stalls visible.
5. **Write.**
   - It declares the event types and data fields.
   - For each retired (or squashed) instruction it calls `begin_transaction` at fetch and posts every event with `transaction=tx`.
   - It calls `end_transaction` at retire.
   - Times are `cycle × period`.

The data on each event is `seq_num`, `program_counter`, `inst`, `disasm`, `op` (mnemonic), `rob_idx`, `cycles_in_stage` and `stage_cycles`. All of them appear in the sidebar when an event is selected.

### Letters

| Event | Letter | Fill state | Letter |
|---|---|---|---|
| fetch | F | in fetch buffer | f |
| decode | D | in decode | d |
| rename | N | in rename | n |
| dispatch | S | in issue queue | q |
| issue | I | executing | x |
| cii_send | V | queued in VPU | v |
| cii_opreq | O | VPU executing | e |
| cii_wb | W | VPU writeback | w |
| complete | C | waiting in ROB | r |
| retire | R | | |
| retire_squashed | X | | |

## 5. Adding catscan tracing to any CPU

The recipe works for any in-order or out-of-order core, whatever the HDL.

### Step 1: Gate it behind an elaboration parameter

Add a boolean core parameter, defaulting to off (BOOM: `enablePipeViewPrintf` / `PIPEVIEW_PRINTF`), and put **all** trace logic under `if (param)`. The default build is then bit-identical. Trace builds are a separate config, e.g. `WithBoomPipeViewPrintf ++ <BaseConfig>`.

### Step 2: Give every instruction an ID at fetch

- Add an optional debug field to the instruction/uop bundle, e.g. `val debug_seq = if (TRACE) Some(UInt(32.W)) else None`.
- Set it where instructions enter the machine (fetch buffer or decode input) from a counter that adds the number of instructions accepted that cycle. In-slot numbering is `base + PopCount(valid mask below this slot)`.
- The field then rides along automatically with every copy of the bundle.

### Step 3: Print one line per stage

At each stage boundary, print a line under the stage's *handshake* condition: valid && ready, a fire, or a grant.

```scala
when (stage_fire(w)) { printf("O3PV <stage> %d %d\n", cycle, uop.debug_seq.get /* or rob_idx */) }
```

Guidelines:

- **Use one cycle counter** for every line.
- **Print once per occurrence.** If an instruction can sit in a stage for several cycles (e.g. decode under backpressure), print only on entry. BOOM compares with a `RegNext` of the seq and only prints when it changes.
- **Front end:** print the seq. **Back end:** print whichever key is cheapest (the ROB or tag index), as long as one line binds that key to the seq (`dispatch`).
- **Mandatory events:** fetch (with PC and instruction bits), dispatch (binding seq to back-end key), retire. Everything else is optional resolution; add stages where you want to see waiting time.
- **Flushes:** you don't have to print anything. An instruction that never retires is inferred as squashed.

### Step 4: Reach internal signals without changing the design

If a stage lives inside generated or third-party modules you don't want to edit, read its signals from the core's trace block. In Chisel 6, use `chisel3.util.experimental.BoringUtils.tapAndRead(signal)`. BOOM's vector issue queues and the CII coprocessor are traced this way. In SystemVerilog, use hierarchical references or `bind` a trace module.

### Step 5: Lines without a cycle

Some existing debug printfs have no timestamp; BOOM's `[vec]` trace is an example. Print a per-cycle marker (`O3PV cyc %d`) and have the analysis stamp each line with the most recent marker. That gives exact cycle attribution without touching the other module.

### Step 6: Adapt the converter

`boom_pipeview_to_es.py` is driven by small tables. For a new core, edit:

- `STAGES`: point events in pipeline order. This order also breaks ties between same-cycle events.
- `ROB_KEYED`: stages whose key is the back-end index rather than the seq.
- `STATE_AFTER`: the state an instruction is in after each event. This drives the fill events and the `stage_cycles` summary.
- The cfg files: letters for any new events.

### Alternative: write `.es` directly

If the testbench is Python (cocotb), or can call a DPI function, it can call `perf_streams` itself: `EventStreamWriterWith(Transactions)(path)`, then `define_event`, `begin_transaction`, `post_event`, `end_transaction`. That skips the text step. The text printf route is used here because it needs no testbench changes and works on any simulator.

## 6. Notes and limitations

- **Cost.** Each traced build is a separate elaboration. Runs need `+verbose`, and the `.out` file grows by roughly 10 lines per instruction. Run long tests on `/tmp`, or turn off the FSDB waveform if disk is tight.
- **Transaction-view bug.** `--onload-command 'zoom 1'` crashes catscan in transaction view.
- **Fill events make the files much bigger.** Use `--no-fill` for long runs when you only need the stage events.
- **Mispredicted paths.** Wrong-path instructions show up as `X` rows. Hide them with `--drop-squashed`.
