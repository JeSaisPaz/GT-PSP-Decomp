/* GT PSP EBOOT 0x0019cbb4 - float member +0x24 of the indexed table entry. */
#include "c2r3_ops.h"
float r3ops_0019cbb4_entry24(R3OpsTableObj *obj, u32 index)
{
    return GT_LOAD_P(R3OpsEntry, obj->entries)[index].value_24;
}
