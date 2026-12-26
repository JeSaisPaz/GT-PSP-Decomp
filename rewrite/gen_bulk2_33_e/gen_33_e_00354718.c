/* GT PSP EBOOT 0x00354718 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354718(float fvalue, u32 value2)
{
  u32 word;
  word = (u32) (fvalue * gen_data_004b21d8);
  if (((s32) word) < 0)
  {
    word = 0;
  }
  if (0xff < ((s32) word))
  {
    word = 0xff;
  }
  gen_callee_0035453c(value2, word & 0xff);
  return;
}
