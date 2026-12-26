/* GT PSP EBOOT 0x0042dd10 - calls 0x002a55a0 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042dd10(R8uStreamObject *self, u8 value)
{
    r8u_stream_op_002a55a0(self, value);
    return self;
}
