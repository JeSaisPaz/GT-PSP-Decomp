/* GT PSP EBOOT 0x0037348c - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_0037348c(u32 value, u32 value2)
{
  u32 state;
  u32 result;
  state = value2 & 3;
  result = 0;
  if (state == 1)
  {
    result = 2;
  }
  else
    if (state == 0)
  {
    result = 1;
  }
  else
    if (state == 2)
  {
    result = 3;
  }
  if ((value2 & 8) != 0)
  {
    result = result | 0x100;
  }
  result = (((value2 & 0x800) | (value2 & 0x400)) | (value2 & 0x200)) | result;
  if ((value2 & 0x4000) != 0)
  {
    result = result | 4;
  }
  return gen_callee_00476870(value, result, 0x1a4);
}
