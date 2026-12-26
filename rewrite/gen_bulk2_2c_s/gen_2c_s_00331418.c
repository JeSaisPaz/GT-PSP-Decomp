/* GT PSP EBOOT 0x00331418 - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_00331418(void)
{
  u32 offset;
  s32 word;
  offset = gen_callee_00476948();
  word = offset - 0x2800;
  if (offset < 0x2800)
  {
    word = 0;
  }
  return word;
}
