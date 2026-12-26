/* GT PSP EBOOT 0x0019cb98 - float member +0x20 of the indexed table entry. */
#include "c2r3_ops.h"
float r3ops_0019cb98_entry20(R3OpsTableObj *obj, u32 index)
{
    return GT_LOAD_P(R3OpsEntry, obj->entries)[index].value_20;
}
