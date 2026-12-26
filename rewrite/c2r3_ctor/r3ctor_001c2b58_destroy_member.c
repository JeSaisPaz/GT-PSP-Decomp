/* GT PSP EBOOT 0x001c2b58 - destroy member +0x188 then forward base. */
#include "c2r3_ctor.h"
u32 r3ctor_001c2b58_destroy_member(R3DestroyObj *obj, float fvalue2)
{
  (void) fvalue2;
    GT_STORE_P(obj->vtable_000 , r3_vtbl_004c9190);
    fn_002f70f8(&obj->member_188);
    return fn_001aa074(obj);
}
