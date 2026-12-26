/* GT PSP EBOOT 0x0042d9d8 - calls 0x002a51f8 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042d9d8(R8uStreamObject *self, void *object2)
{
    r8u_stream_op_002a51f8(self, object2);
    return self;
}
