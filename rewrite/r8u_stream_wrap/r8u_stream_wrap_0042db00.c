/* GT PSP EBOOT 0x0042db00 - calls 0x002a5360 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042db00(R8uStreamObject *self, u16 value)
{
    r8u_stream_op_002a5360(self, value);
    return self;
}
