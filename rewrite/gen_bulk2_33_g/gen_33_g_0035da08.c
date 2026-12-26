/* GT PSP EBOOT 0x0035da08 - leaf helper */
#include "gen_bulk2_33_g.h"

s32 gen_33_g_0035da08(void *value)
{
  GenFrame_0035da08 frame;
  u32 result;
  s32 offset;
  result = gen_callee2_0035d664(value);
  offset = gen_callee_0037a884(result, frame.f_50);
  if ((offset == 0) && ((frame.f_4c & 0xf000) == 0x8000))
  {
    result = gen_callee_0035d664(value);
    offset = gen_callee_0037a88c(result, 0, 1);
    return frame.f_40 - offset;
  }
  return 0;
}
