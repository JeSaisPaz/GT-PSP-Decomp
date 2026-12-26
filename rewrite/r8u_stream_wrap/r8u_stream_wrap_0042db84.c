/* GT PSP EBOOT 0x0042db84 - calls 0x002a53f0 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042db84(R8uStreamObject *self, s16 value)
{
    r8u_stream_op_002a53f0(self, (s32)value);
    return self;
}
