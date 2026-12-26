/* Gran Turismo PSP EBOOT - Range 1 script/replay rewrites. */
#ifndef GT_R1_SCRIPT_H
#define GT_R1_SCRIPT_H
#include "../r1_core/r1_common.h"

/* 16-byte script object record stored in the table whose pointer lives at 0x004deacc. */
typedef struct GtScriptRecord {
    u32 field_00;           /* +0x00 */
    u32 field_04;           /* +0x04 */
    u32 field_08;           /* +0x08 */
    u32 field_0c;           /* +0x0c */
} GtScriptRecord;

extern GT_PTR32(GtScriptRecord) const r1_script_records_004deacc;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(GtScriptRecord) == 0x10, "GtScriptRecord size");
#endif

u32 fn_str_hobject_0001b_callee(u32 index, const GtScriptRecord *source);

#endif
