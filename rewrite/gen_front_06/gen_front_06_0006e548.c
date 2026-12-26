/* GT PSP EBOOT 0x0006e548 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e548(GenObj_front_06_arg0_5ea719 *value, GenObj_front_06_arg1_89f11d *object2)
{
  float fvalue;
  u32 result;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue = object2->f_1c;
  fvalue2 = object2->f_18;
  value->f_48 = object2->f_14;
  value->f_50 = fvalue;
  value->f_4c = fvalue2;
  fvalue3 = object2->f_28;
  fvalue5 = object2->f_24;
  value->f_54 = object2->f_20;
  value->f_5c = fvalue3;
  value->f_58 = fvalue5;
  fvalue4 = object2->f_34;
  fvalue6 = object2->f_30;
  value->f_60 = object2->f_2c;
  value->f_68 = fvalue4;
  value->f_64 = fvalue6;
  value->f_6c = object2->f_4;
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0006e548_1, GT_LOAD_P(GenVt_0006e548_object2, object2->f_0)->f_18)(object2, object2, ((void *) value) + 0x54, ((void *) object2) + 0x2c, ((void *) value) + 0x60));
  value->f_70 = GenBitsF32((u32) result);
  return;
}
