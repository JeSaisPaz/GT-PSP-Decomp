/* GT PSP EBOOT 0x0035dcdc - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_0035dcdc(s32 value, u64 *object2, u32 *object3)
{
  GenFrame_0035dcdc frame;
  u32 result;
  u32 *handle;
  s32 *handle2;
  u32 word;
  u64 result2;
  u32 result3;
  if (((*object3) & 4) != 0)
  {
    return;
  }
  result = gen_callee_00375794(0, 0);
  result3 = gen_callee_00377bf4(result);
  gen_callee2_00375794(0, gen_arru8_004b1b14);
  handle = gen_callee_00373d40();
  *handle = 0;
  result2 = gen_callee_00379c1c(value, frame.f_30);
  if (value == frame.f_30[0])
  {
    word = *object3;
  }
  else
  {
    handle2 = gen_callee_00373d40();
    if ((*handle2) != 0x22)
    {
      *object2 = result2;
      goto label_1;
    }
    word = *object3;
  }
  *object3 = word | 4;
  label_1:
  gen_callee_00375794(0, result3);

  gen_callee_00331254(result3);
  return;
}
