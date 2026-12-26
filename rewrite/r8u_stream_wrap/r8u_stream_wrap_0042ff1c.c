/* GT PSP EBOOT 0x0042ff1c - calls 0x002a5d34 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042ff1c(R8uStreamObject *self, void *object2)
{
    r8u_stream_op_002a5d34(self, object2);
    return self;
}
