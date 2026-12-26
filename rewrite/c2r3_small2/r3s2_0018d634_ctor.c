/* GT PSP EBOOT 0x0018d634 - run the base constructor, store the vtable and clear members +0x14 and +0x18. */
#include "c2r3_small2.h"

void r3s2_0018d634_ctor(R3SimpleVtableObj *obj)
{
    r3_small2_base_00272acc(obj);
    GT_STORE_P(obj->vtable_00 , r3_small2_vtable_004c8620);
    obj->byte_18 = 0;
    obj->word_14 = 0;
}
