/* GT PSP EBOOT 0x0042d4d8 - calls 0x0029eb88 on self and returns self */
#include "r8u_stream_wrap.h"

R8uRefBox *r8u_stream_wrap_0042d4d8(R8uRefBox *self, u32 value_word)
{
  u8 value = (u8) value_word;
    r8u_value_op_0029eb88(self, value);
    return self;
}
