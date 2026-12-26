#!/usr/bin/env python3
"""Generate the runtime import-name table from tools/trace/imports.json."""
import json, sys
from pathlib import Path

src = Path(sys.argv[1] if len(sys.argv) > 1 else "tools/trace/imports.json")
out = Path(sys.argv[2] if len(sys.argv) > 2 else "work/recomp/generated/import_names.inc")
data = json.loads(src.read_text())
out.parent.mkdir(parents=True, exist_ok=True)
lines = ["// generated from tools/trace/imports.json; do not edit",
         "struct GtImportName { const char* lib; std::uint32_t nid; const char* name; };",
         "static const GtImportName kGtImportNames[] = {"]
for e in data:
    lib = e["lib"].replace("\\", "\\\\").replace('"', '\\"')
    name = e["name"].replace("\\", "\\\\").replace('"', '\\"')
    lines.append(f'    {{"{lib}", {int(e["nid"])}u, "{name}"}},')
lines.append("};")
out.write_text("\n".join(lines) + "\n")
