#!/usr/bin/env bash
# Regression test: synth header parsing must follow quoted #include directives.
set -euo pipefail
cd "$(dirname "$0")/../../.."
td=$(mktemp -d)
trap 'rm -rf "$td"' EXIT
cat > "$td/leaf_types.h" <<'EOF'
typedef struct R3SampleInner {
    unsigned int word;
} R3SampleInner;
typedef void (*R3SampleFn)(void);
#define GT_PTR32(T) T *
#define GT_FNPTR32(FnT) FnT
typedef struct R3SampleOuter {
    GT_PTR32(R3SampleInner) inner;
    float value;
    GT_FNPTR32(R3SampleFn) callback;
} R3SampleOuter;
EOF
cat > "$td/sub.h" <<'EOF'
#include "leaf_types.h"
EOF
cat > "$td/top.h" <<'EOF'
#include "sub.h"
void sample_fn(R3SampleOuter *self);
EOF
python3 - "$td/top.h" <<'PY'
import sys
sys.path.insert(0, "tools/diff")
import synth
header = sys.argv[1]
structs, aliases = synth.parse_header(header)
assert "R3SampleOuter" in structs and "R3SampleInner" in structs, structs.keys()
protos = synth.parse_prototype(header, header, "sample_fn", aliases)
assert protos and protos[0]["base"] == "R3SampleOuter" and protos[0]["ptr"] == 1, protos
layout = synth.probe_layout_records(header, structs)
assert layout["R3SampleOuter"]["offsets"]["inner"] == 0, layout
assert layout["R3SampleOuter"]["offsets"]["value"] == 4, layout
fields = {f["name"]: f for f in structs["R3SampleOuter"]}
assert fields["inner"]["ptr"] == 1 and fields["inner"]["base"] == "R3SampleInner", fields
assert fields["callback"]["fnptr"], fields
print("synth include parse OK")
PY
echo "test_synth_includes.sh: PASS"
