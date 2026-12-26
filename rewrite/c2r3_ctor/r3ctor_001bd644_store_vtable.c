/* GT PSP EBOOT 0x001bd644 - call initializer, store vtable, return vtable. */
#include "c2r3_ctor.h"
u8 *r3ctor_001bd644_store_vtable(R3VtableObj *obj)
{
    fn_00257828(obj);
    GT_STORE_P(obj->vtable_000 , r3_vtbl_004caff8);
    return r3_vtbl_004caff8;
}
