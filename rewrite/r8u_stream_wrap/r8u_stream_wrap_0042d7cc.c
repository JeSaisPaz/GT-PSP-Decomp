/* GT PSP EBOOT 0x0042d7cc - calls 0x002a4f88 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042d7cc(R8uStreamObject *self, void *object2)
{
    r8u_stream_op_002a4f88(self, object2);
    return self;
}
