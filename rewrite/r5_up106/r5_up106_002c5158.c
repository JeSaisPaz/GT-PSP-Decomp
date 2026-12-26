/* GT PSP EBOOT 0x002c5158 - leaf helper */
#include "r5_up106.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 *r5_up106_002c5158(u32 source)
{
  u32 *data_ptr;
  u32 *frame_ptr;
  callee_003304e0(gen_arru8_004fbfa0);
  data_ptr = callee_003277d8(gen_arru8_004fbfc8, 0);
  frame_ptr = 0;
  if (data_ptr != 0)
  {
    callee_002c4bac(data_ptr);
    frame_ptr = data_ptr;
  }
  callee_0033057c(gen_arru8_004fbfa0);
  data_ptr = 0;
  if (frame_ptr != 0)
  {
    *frame_ptr = source;
    data_ptr = frame_ptr;
  }
  return data_ptr;
}
