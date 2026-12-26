/* GT PSP EBOOT 0x0034a780 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034a780(GenObj_33_c_arg2_58271b *value, GenObj_33_c_arg1_af4f39 *object2, GenObj_33_c_arg2_58271b *value3)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  gen_callee_0034a734(value, object2);
  fvalue3 = value3->f_30;
  fvalue9 = value3->f_34;
  fvalue = object2->f_c;
  fvalue5 = object2->f_1c;
  fvalue6 = object2->f_4;
  fvalue10 = object2->f_14;
  fvalue4 = object2->f_8;
  fvalue11 = object2->f_18;
  fvalue2 = value3->f_38;
  fvalue8 = object2->f_24;
  fvalue7 = object2->f_28;
  fvalue12 = object2->f_2c;
  value->f_30 = (((object2->f_0 * fvalue3) + (object2->f_10 * fvalue9)) + (object2->f_20 * fvalue2)) + value->f_30;
  value->f_3c = (((fvalue3 * fvalue) + (fvalue9 * fvalue5)) + (fvalue2 * fvalue12)) + value->f_3c;
  value->f_34 = (((fvalue3 * fvalue6) + (fvalue9 * fvalue10)) + (fvalue2 * fvalue8)) + value->f_34;
  value->f_38 = (((fvalue3 * fvalue4) + (fvalue9 * fvalue11)) + (fvalue2 * fvalue7)) + value->f_38;
  return;
}
