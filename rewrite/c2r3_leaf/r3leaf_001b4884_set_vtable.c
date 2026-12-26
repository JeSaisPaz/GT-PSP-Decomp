/* GT PSP EBOOT 0x001b4884 - install the table at +0. */
#include "c2r3_leaf.h"
u8 *r3leaf_001b4884_set_vtable(R3HLeafVtableObj *obj)
{
    GT_STORE_P(obj->vtable_000 , r3_vtable_004caf10);
    return r3_vtable_004caf10;
}
