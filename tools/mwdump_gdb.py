"""GDB side of tools/mwdump.py: dump a compiler's PCode, scheduler and allocator state.

Runs inside GDB, sourced by the command file that mwdump.py writes. It subclasses the recorder of
Raikaru/mwccps2-debugger (MIT, see CREDITS.md), which walks the PCode, scheduler and allocator
lists from a profile, and adds:

  - a function filter that also accepts the mangled form of a C++ name;
  - breakpoints that are switched on only inside the chosen function, so a big file stays quick;
  - the whole interference graph at the colourer's entry (regalloc-*.json "graph"): every node's
    register, flags, spill weight, degree and neighbours, which the upstream capture leaves out.

Usage inside GDB, with the upstream gdb/ folder on sys.path:
    source tools/mwdump_gdb.py
    mwdump-capture --profile P --output DIR --function NAME
    continue
    mwdump-capture-stop
"""
from __future__ import annotations

import os
import struct
import sys

import gdb

UPSTREAM = os.environ["MWDUMP_UPSTREAM_GDB"]
if UPSTREAM not in sys.path:
    sys.path.insert(0, UPSTREAM)

import mwccps2_capture as up  # noqa: E402
import mwccps2_profile_model as model  # noqa: E402
from mwccps2_profile_model import address, fingerprint_executable, load_profile  # noqa: E402


def operand(memory, pointer, profile, block_ids):
    """The upstream decoder, with field offsets from the profile: a 2.3 operand is 14 bytes and
    keeps a label's or an immediate's payload at +2, where 2.4 keeps it at +4."""
    layout = profile["pcode_layout"]["operand"]
    fields = layout["fields"]
    stride = int(profile["pcode_layout"]["instruction"]["operand_stride"])
    data = model._read(memory, pointer, stride, "PCode operand")
    tag = data[int(fields["tag_u8"])]
    kind = layout.get("tags", {}).get(str(tag), "unknown")
    result = {"tag": tag, "kind": kind, "attributes": f"0x{model.u16(data, int(fields['attributes_u16'])):04x}", "raw": data.hex()}
    if kind == "register":
        cls = data[int(fields["register_class_u8"])]
        labels = layout.get("register_classes", [])
        result.update(register_class=cls, register_class_name=labels[cls] if cls < len(labels) else f"class{cls}",
                      register=model.u16(data, int(fields["payload_u32"])))
    elif kind == "system_register":
        result["system_register"] = model.u16(data, int(fields["payload_u32"]))
    elif kind in ("immediate", "inline_immediate", "memory"):
        result.update(value=model.i32(data, int(fields.get(f"{kind}_value_u32", fields["payload_u32"]))),
                      object_pointer=f"0x{model.u32(data, int(fields.get(f'{kind}_object_u32', fields['secondary_u32']))):08x}")
    elif kind == "label":
        payload = model.u32(data, int(fields.get("label_u32", fields["payload_u32"])))
        label = profile["pcode_layout"]["label_record"]
        try:
            d = model._read(memory, payload, 12, "label record")
        except model.MemoryReadError:
            result["label_state"] = "unreadable"
        else:
            if model.u16(d, int(label["bound_u16_offset"])) == 1:
                result.update(label_index=model.u16(d, int(label["index_u16_offset"])), block_id=block_ids.get(model.u32(d, int(label["block_pointer_offset"]))))
            else:
                result["label_state"] = "unbound"
    elif kind != "placeholder":
        result.update(payload=f"0x{model.u32(data, int(fields['payload_u32'])):08x}")
    return result


model._operand = operand


def wanted(name, function):
    """FUNC matches its own name, or a mangled FUNC matches the short name the compiler holds
    (several functions can then match; mwdump_read.py tells them apart by their number)."""
    return function is None or name == function or function.startswith(name + "__")


class Recorder(up._Recorder):
    def install(self):
        super().install()
        entry_and_return = self.breakpoints[:2]
        self.toggled = [b for b in self.breakpoints if b not in entry_and_return]
        self.set_armed(self.function_filter is None)

    def set_armed(self, on):
        for b in self.toggled:
            b.enabled = on

    def enter_function(self, name):
        self.current_function = name
        self.function_sequence += 1
        self.stage_sequence = 0
        self.active = wanted(name, self.function_filter)
        if self.active:
            self.set_armed(True)
            gdb.write(f"MWDUMP: capturing {name}\n")

    def leave_function(self):
        if self.active and self.function_filter is not None:
            self.set_armed(False)
        self.active = False
        self.current_function = ""

    def read_graph(self):
        """Every node of the current class, physical registers included, with its neighbours."""
        ra = self.profile["register_allocation"]
        g = ra["globals"]
        if "register_end" not in g:
            return None
        mem = self.memory()
        cls = struct.unpack("<b", mem.read(address(g["coloring_class"]), 1))[0]
        first = struct.unpack("<i", mem.read(address(g["physical_slots"]) + cls * 4, 4))[0]
        end = struct.unpack("<i", mem.read(address(g["register_end"]) + cls * 4, 4))[0]
        base = struct.unpack("<I", mem.read(address(g["interferencegraph"]), 4))[0]
        stride = int(ra["node_stride"])
        raw = mem.read(base, stride * end)
        nodes = []
        for i in range(end):
            d = raw[i * stride:(i + 1) * stride]
            ident = struct.unpack_from("<h", d, 16)[0]
            edges = []
            e = struct.unpack_from("<I", d, 26)[0]
            seen = set()
            while e and e not in seen:
                seen.add(e)
                lo, hi = struct.unpack("<hh", mem.read(e + 12, 4))
                left, right = struct.unpack("<II", mem.read(e + 4, 8))
                if ident < hi:
                    edges.append(int(hi))
                    e = left
                else:
                    edges.append(int(lo))
                    e = right
            nodes.append({
                "reg": i,
                "id": int(ident),
                "color": struct.unpack_from("<h", d, 18)[0],
                "flags": struct.unpack_from("<H", d, 20)[0],
                "degree_left": struct.unpack_from("<h", d, 22)[0],
                "weight": struct.unpack_from("<i", d, 12)[0],
                "alias": struct.unpack_from("<I", d, 8)[0],
                "pointer4": struct.unpack_from("<I", d, 4)[0],
                "neighbours": edges,
            })
        def words(table, row, count):
            return list(struct.unpack(f"<{count}i", mem.read(address(g[table]) + row * 32 * 4, count * 4)))

        def word(table):
            return struct.unpack("<i", mem.read(address(g[table]) + cls * 4, 4))[0]
        reserved = mem.read(address(g["reserved_table"]) + cls * 32, 32)
        return {"class": cls, "first_virtual": first, "end": end, "nodes": nodes,
                "k": sum(1 for i in range(first) if not reserved[i]),
                "reserved": [i for i in range(first) if reserved[i]],
                "volatile": [r for r in words("volatile_table", cls, word("volatile_count")) if not reserved[r]],
                "saved": words("saved_table", cls, word("saved_count")),
                "saved_start": struct.unpack("<h", mem.read(address(g["saved_used_start"]), 2))[0]}

    def capture_scheduler(self, sequence, ready, selected):
        try:
            for node in ready:
                node["text"] = render(self.memory(), self.profile, node["pcode"])
        except Exception as exc:
            self.error("scheduler-text", exc)
        super().capture_scheduler(sequence, ready, selected)

    def capture_graph(self):
        try:
            self.pending_graph = self.read_graph()
        except Exception as exc:
            self.error("graph", exc)
            self.pending_graph = None

    def capture_regalloc(self, head, result):
        try:
            capture = up.collect_regalloc_list(self.memory(), self.profile, head, self.max_nodes)
            capture["colorgraph_result"] = result
            colored = self.read_graph()  # the colours are known now
            before = getattr(self, "pending_graph", None)
            if colored and before:
                for n, b in zip(colored["nodes"], before["nodes"]):
                    n["degree_at_colouring"] = b["degree_left"]
            capture["graph"] = colored
            name = f"{self.prefix()}-regalloc-{self.regalloc_sequence:02d}-{up._slug(capture['class']['name'])}"
            up._write_json(self.output / f"{name}.json", capture)
            up._write_text(self.output / f"{name}.txt", up.format_regalloc(capture))
            self.artifacts.append({"kind": "regalloc", "function": self.current_function,
                                   "register_class": capture["class"]["name"], "json": f"{name}.json",
                                   "text": f"{name}.txt", "nodes": capture["node_count"]})
            self.regalloc_sequence += 1
        except Exception as exc:
            self.error("regalloc", exc)


def render(memory, profile, pcode):
    """One line for an instruction the scheduler is looking at."""
    fields = profile["pcode_layout"]["instruction"]
    inf = fields["fields"]
    head = memory.read(pcode, int(fields["header_size"]))
    op = model.u16(head, int(inf["opcode_u16"]))
    count = model.i16(head, int(inf["operand_count_i16"]))
    ops = [operand(memory, pcode + int(fields["header_size"]) + i * int(fields["operand_stride"]), profile, {})
           for i in range(count if 0 <= count <= 32 else 0)]
    text = ", ".join(model._render_operand(o) for o in ops)
    return model._opcode(memory, profile, op)["mnemonic"] + " " + text.replace("BNone", "B?")


class GraphAtColorEntry(up._ColorgraphEntry):
    def stop(self):
        if self.recorder.active:
            self.recorder.capture_graph()
        return super().stop()


up._ColorgraphEntry = GraphAtColorEntry
RECORDER = None


class Start(gdb.Command):
    def __init__(self):
        super().__init__("mwdump-capture", gdb.COMMAND_USER)

    def invoke(self, argument, from_tty):
        global RECORDER
        a = gdb.string_to_argv(argument)
        o = {"profile": None, "output": None, "function": None, "max_blocks": 4096,
             "max_instructions": 65536, "max_nodes": 32767}
        for k, v in zip(a[0::2], a[1::2]):
            o[k[2:]] = v
        profile = load_profile(o["profile"])
        exe = fingerprint_executable(gdb.current_progspace().filename, profile)
        RECORDER = Recorder(profile, exe, o)
        gdb.write(f"MWDUMP: armed for {profile['display_name']}\n")


class Stop(gdb.Command):
    def __init__(self):
        super().__init__("mwdump-capture-stop", gdb.COMMAND_USER)

    def invoke(self, argument, from_tty):
        RECORDER.stop()


Start()
Stop()
