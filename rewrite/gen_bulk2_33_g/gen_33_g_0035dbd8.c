/* GT PSP EBOOT 0x0035dbd8 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_0035dbd8(s32 value, float *object2, u32 *object3)
{
  GenFrame_0035dbd8 frame;
  u32 result;
  u32 *handle;
  s32 *handle2;
  u32 word;
  float fvalue;
  u32 result2;
  if (((*object3) & 4) != 0)
  {
    return;
  }
  result = gen_callee_00375794(0, 0);
  result2 = gen_callee_00377bf4(result);
  gen_callee2_00375794(0, gen_arru8_004b1b14);
  handle = gen_callee_00373d40();
  *handle = 0;
  fvalue = gen_callee_00379c58(value, frame.f_40);
  if (value == frame.f_40[0])
  {
    word = *object3;
  }
  else
  {
    handle2 = gen_callee_00373d40();
    if ((*handle2) != 0x22)
    {
      *object2 = fvalue;
      goto label_1;
    }
    word = *object3;
  }
  *object3 = word | 4;
  label_1:
  gen_callee_00375794(0, result2);

  gen_callee_00331254(result2);
  return;
}
