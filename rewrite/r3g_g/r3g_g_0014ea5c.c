/* GT PSP EBOOT 0x0014ea5c - leaf helper */
#include "r3g_g.h"
#include "../include/gt_fpu.h"

void r3g_g_0014ea5c(R4uObj_0014ea5c_value *value, R4uObj_0014ea5c_object2 *object2)
{
  s32 tmp;
  R4uObj_0014ea5c_tmp2 *tmp2;
  u32 tmp3;
  float fval;
  u8 buf[4];
  u32 tmp4;
  u8 buf2[4];
  u8 buf3[4];
  tmp2 = GT_LOAD_P(void, value->f_8);
  tmp2->f_50f = 0;
  tmp2->f_502 = tmp2->f_500;
  tmp2->f_50e = 0;
  tmp2->f_50a = 0;
  tmp2->f_500 = 0;
  r3g_callee_0014e5ec(value, 0, 0, 0);
  tmp2->f_520 = object2->f_8;
  tmp3 = object2->f_0;
  tmp2->f_530 = tmp3;
  tmp2->f_534 = tmp3;
  tmp2->f_538 = object2->f_4;
  r3g_callee_001527b4(gt_fpu_from_bits(object2->f_4), value);
  tmp3 = object2->f_c;
  tmp2->f_510 = 0;
  tmp2->f_53c = tmp3;
  tmp = object2->f_10;
  if (tmp == 2)
  {
    tmp2->f_510 = 1;
    tmp = object2->f_10;
  }
  if (tmp == 1)
  {
    tmp2->f_512 = 1;
  }
  tmp3 = tmp2->f_520;
  fval = (float) r3g_callee_0014e550(gt_fpu_from_bits(tmp3));
  tmp2->f_51c = tmp3;
  tmp2->f_518 = fval * 0.6667f;
  r3g_callee_0014be10(0, value, &tmp4, buf, buf2, buf3);
  tmp2->f_560 = tmp4;
  return;
}
