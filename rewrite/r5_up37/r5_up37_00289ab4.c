/* GT PSP EBOOT 0x00289ab4 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up37_00289ab4(GenObj_up37_arg0_245ce5 *source, void *input, u32 target)
{
  void *data_ptr;
  s32 byte_position;
  data_ptr = (void *) GT_LOAD_P(void, source->f_18_ptr);
  if (data_ptr == GT_LOAD_P(void, source->f_1c))
  {
    callee_00427298(((void *) source) + 0x14, data_ptr, ((void *) source) + 0x20);
  }
  else
  {
    byte_position = 0;
    if (data_ptr != 0)
    {
      callee_002aa3a8(data_ptr, ((void *) source) + 0x20);
      byte_position = source->f_18;
    }
    source->f_18 = byte_position + 4;
  }
  callee_00289574(source, input, target);
  return;
}
