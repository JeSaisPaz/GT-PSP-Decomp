/* GT PSP EBOOT 0x0035da80 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_0035da80(u32 value, GenObj_33_g_arg1_cd63f9 *object2, u32 *object3)
{
  GenFrame_0035da80 frame;
  u32 result;
  u32 *handle;
  s32 state;
  u32 word;
  s32 *handle2;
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
  state = gen_callee_003775d8(value, gen_arru8_004b1b18, &frame.f_30);
  if (state == 0)
  {
    label_1:
    word = *object3;

  }
  else
  {
    if (state != (-1))
    {
      handle2 = gen_callee_00373d40();
      if ((*handle2) != 0x22)
      {
        object2->f_0 = frame.f_30;
        object2->f_4 = frame.f_2c;
        goto label_2;
      }
      goto label_1;
    }
    word = *object3;
  }
  *object3 = word | 4;
  label_2:
  gen_callee_00375794(0, result2);

  gen_callee_00331254(result2);
  return;
}
