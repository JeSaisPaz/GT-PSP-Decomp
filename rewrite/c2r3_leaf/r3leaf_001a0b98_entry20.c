/* GT PSP EBOOT 0x001a0b98 - float member +0x20 of entry index in the table at +0xa8. */
#include "c2r3_leaf.h"
float r3leaf_001a0b98_entry20(R3H171TableObj *obj, u32 index)
{
    return GT_LOAD_P(R3H171Entry, obj->entries_0a8)[index].value_20;
}
