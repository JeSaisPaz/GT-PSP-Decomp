/* GT PSP EBOOT 0x0042dc8c - calls 0x002a5510 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042dc8c(R8uStreamObject *self, s8 value)
{
    r8u_stream_op_002a5510(self, (s32)value);
    return self;
}
