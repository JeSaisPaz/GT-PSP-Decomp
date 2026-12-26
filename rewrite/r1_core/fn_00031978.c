/* GT PSP EBOOT 0x00031978 - construct a core object with vtable 0x004b9cd8 and subobject at +0x18. */
#include "r1_core.h"

u32 fn_00031978(GtObjectPrefix *self)
{
    GtCoreSlot18Object *object = (GtCoreSlot18Object *)self;

    core_base_ctor_00272acc(self);
    GT_STORE_P(object->header.vtbl , core_vtable_004b9cd8);
    return core_ctor_0010ba6c(&object->field_18);
}
