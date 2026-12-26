/* GT PSP EBOOT 0x0042dc08 - calls 0x002a5480 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042dc08(R8uStreamObject *self, u8 value)
{
    r8u_stream_op_002a5480(self, value);
    return self;
}
