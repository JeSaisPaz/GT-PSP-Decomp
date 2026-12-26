/* GT PSP EBOOT 0x001b1828 - forward the address of the byte member at +0x138. */
#include "c2r3_mode.h"
u32 r3mode_001b1828_forward_add(R3ByteFieldObj *obj)
{
    return fn_0031c80c(&obj->field_138);
}
