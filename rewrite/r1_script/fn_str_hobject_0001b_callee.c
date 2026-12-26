/* GT PSP EBOOT 0x0001bb28 - copy a 16-byte script record into the global record table. */
#include "r1_script.h"

u32 fn_str_hobject_0001b_callee(u32 index, const GtScriptRecord *source)
{
    GtScriptRecord *target = &GT_LOAD_P(GtScriptRecord, r1_script_records_004deacc)[index];

    target->field_0c = source->field_0c;
    target->field_00 = source->field_00;
    target->field_04 = source->field_04;
    target->field_08 = source->field_08;
    return source->field_0c;
}
