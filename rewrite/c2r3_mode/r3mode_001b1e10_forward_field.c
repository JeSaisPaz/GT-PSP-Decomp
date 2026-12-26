/* GT PSP EBOOT 0x001b1e10 - forward self and the pointer member at +0x138. */
#include "c2r3_mode.h"
u32 r3mode_001b1e10_forward_field(R3PointerFieldObj *obj)
{
    return fn_001b1d48(obj, GT_LOAD_P(u32, obj->field_138));
}
