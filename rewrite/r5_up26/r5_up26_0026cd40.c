/* GT PSP EBOOT 0x0026cd40 - leaf helper */
#include "r5_up26.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up26_0026cd40(GenObj_up26_arg0_b53f73 *source, u8 input)
{
  GenFrame_0026cd40 frame;
  u8 *data_ptr;
  s32 byte_position;
  data_ptr = (void *) GT_LOAD_P(void, source->f_1c_ptr);
  if (data_ptr == GT_LOAD_P(void, source->f_20))
  {
    frame.f_20[0] = input;
    callee_00420aec(((void *) source) + 0x18, data_ptr, frame.f_20);
  }
  else
  {
    if (data_ptr == 0)
    {
      byte_position = 0;
    }
    else
    {
      *data_ptr = input;
      byte_position = source->f_1c;
    }
    source->f_1c = byte_position + 1;
  }
  return;
}
