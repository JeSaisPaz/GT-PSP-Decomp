/* GT PSP EBOOT 0x0019e9e4 - set the two vtable pointers and run the base constructor. */
#include "c2r3_small1.h"

u32 r3sm_0019e9e4_ctor(R3VtableCarrierObj *obj)
{
    GT_STORE_P(obj->vtable_38 , r3_small_vtable_004b6d00);
    GT_STORE_P(obj->vtable_00 , r3_small_vtable_004b6aa8);
    return r3_small_ctor_00209d40(obj);
}
