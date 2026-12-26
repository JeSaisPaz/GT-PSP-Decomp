/* GT PSP EBOOT 0x0042d598 - calls 0x0029e06c on self and returns self */
#include "r8u_stream_wrap.h"

R8uRefBox *r8u_stream_wrap_0042d598(R8uRefBox *self, s32 value_word)
{
  s8 value = (s8) value_word;
    r8u_value_op_0029e06c(self, (s32)value);
    return self;
}
