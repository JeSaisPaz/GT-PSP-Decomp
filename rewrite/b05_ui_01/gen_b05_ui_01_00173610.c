/* GT PSP EBOOT 0x00173610 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00173610(float fvalue, Arg1Object_564626 *value2)
{
  u32 word;
  fvalue = GenMulF(fvalue, 60.0f);
  word = (u32) gt_fpu_trunc_w(fvalue);
  if (2.1474836e+09f <= fvalue)
  {
    word = gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f)) | 0x80000000;
  }
  value2->u32_1b0 = word;
  return;
}
