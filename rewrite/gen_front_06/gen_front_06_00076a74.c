/* GT PSP EBOOT 0x00076a74 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00076a74(GenObj_front_06_arg0_47ac46 *value, s32 value2, s32 value3, s32 value4)
{
  s32 word;
  s32 word2;
  if (0x18 < value2)
  {
    value2 = 0x18;
  }
  word2 = 0x200000;
  if (value3 != 0)
  {
    word2 = value3;
  }
  word = 0x8000;
  if (value4 != 0)
  {
    word = value4;
  }
  value->f_20 = word;
  value->f_18 = value2;
  value->f_1c = word2;
  return;
}
