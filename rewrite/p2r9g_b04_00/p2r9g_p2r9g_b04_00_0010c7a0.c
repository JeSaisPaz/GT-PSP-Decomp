/* GT PSP EBOOT 0x0010c7a0 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0010c7a0(float value, s32 self, s32 index)
{
  u8 level;
  float value_f;
  value_f = FUN_003624a0(value);
  level = 0x7f;
  if (value_f < (-128.0f))
  {
    value_f = -128.0f;
  }
  else
    if (127.0f <= value_f)
      goto label_1;
  level = (u8) gt_fpu_trunc_w(value_f);
  label_1:
  gen_arru8_004d981c[self * 0x18 + index] = level;

  return;
}
