/* GT PSP EBOOT 0x0042da00 - calls 0x002a5240 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042da00(R8uStreamObject *self, u32 value2)
{
    r8u_stream_op_002a5240(self, value2);
    return self;
}
