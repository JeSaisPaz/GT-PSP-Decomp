/* GT PSP EBOOT 0x000206c0 - initialise a core object with vtable 0x004b9458 and a 0x30-byte child. */
#include "r1_core.h"

void wrap_sysmemuserforus_caller_06c0(GtObjectPrefix *self)
{
    GtCoreChildObject *object = (GtCoreChildObject *)self;

    core_base_ctor_00272acc(self);
    GT_STORE_P(object->header.vtbl , core_vtable_004b9458);
    GT_STORE_P(object->child , core_sub_alloc_0035e344(0x30u));
    core_sub_ctor_000585c0(GT_LOAD_P(void, object->child));
}
