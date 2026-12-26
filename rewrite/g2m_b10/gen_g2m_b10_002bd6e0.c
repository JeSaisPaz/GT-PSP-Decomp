/* GT PSP EBOOT 0x002bd6e0 - leaf helper */
#include "g2m_b10.h"
void gen_g2m_b10_002bd6e0(float fvalue, Arg1Object_29713f *value2)
{
  s32 offset;
  u32 delta;
  value2->s32_40 = gt_fpu_trunc_w(GenMulF(fvalue, 65535.0f)) + value2->s32_40;
  if (value2->s16_3c != 0)
  {
    delta = 0;
    offset = 0;
    do
    {
      delta = delta + 1;
      FUN_002be324(offset + value2->s32_38, gt_fpu_trunc_w(GenMulF(fvalue, 65535.0f)));
      offset = offset + 0x2c;
    }
    while (delta < value2->u16_3c);
  }
  return;
}
