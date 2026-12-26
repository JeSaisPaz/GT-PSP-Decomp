/* GT PSP EBOOT 0x0042d954 - calls 0x002a5158 on self and returns self */
#include "r8u_stream_wrap.h"

R8uStreamObject *r8u_stream_wrap_0042d954(R8uStreamObject *self, void *object2)
{
    r8u_stream_op_002a5158(self, object2);
    return self;
}
