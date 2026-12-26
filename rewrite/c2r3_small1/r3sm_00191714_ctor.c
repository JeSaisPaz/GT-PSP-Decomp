/* GT PSP EBOOT 0x00191714 - set the two vtable pointers and run the base constructor. */
#include "c2r3_small1.h"

u32 r3sm_00191714_ctor(R3VtableCarrierObj *obj)
{
    GT_STORE_P(obj->vtable_38 , r3_small_vtable_004c5d40);
    GT_STORE_P(obj->vtable_00 , r3_small_vtable_004c5ae8);
    return r3_small_ctor_00190d78(obj);
}
