/* GT PSP EBOOT 0x001fc9cc - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fc9cc(Arg0Object_3a1e4e *value, u32 value2, Arg2Object_bced8d *value3)
{
  s32 state;
  u32 word;
  (void) value2;
  FUN_00169850(value3, value2);
  state = FUN_001633dc(value3);
  if (state == 0)
  {
    word = value3->u32_e0;
  }
  else
  {
    value->u32_e4 = value->u32_e4 | 8;
    word = value3->u32_e0;
  }
  if ((word & 0x8000) == 0)
  {
    if ((value3->u32_e4 & 0x40) == 0)
      goto label_1;
    word = value->u32_e4;
  }
  else
  {
    word = value->u32_e4;
  }
  value->u32_e4 = word | 0x40;
  word = value3->u32_e0;
  label_1:
  if ((word & 0x2000) != 0)
  {
    value->u32_e4 = value->u32_e4 | 0x80;
  }

  return;
}
