/* GT PSP EBOOT 0x0042d8d0 - calls 0x002a50b8 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042d8d0(R8uStreamObject *self, void *object2)
{
    r8u_stream_op_002a50b8(self, object2);
    return self;
}
