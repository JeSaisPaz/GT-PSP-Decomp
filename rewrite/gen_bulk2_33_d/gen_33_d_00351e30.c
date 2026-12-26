/* GT PSP EBOOT 0x00351e30 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_00351e30(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5, float fvalue6, GenObj_33_d_arg6_9256ca *object7)
{
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  fvalue7 = gen_data_004b21b4;
  fvalue10 = gen_data_004b21b0 / (fvalue - fvalue2);
  fvalue9 = gen_data_004b21b0 / (fvalue3 - fvalue4);
  fvalue8 = gen_data_004b21b0 / (fvalue5 - fvalue6);
  object7->f_3c = gen_data_004b21b0;
  object7->f_4 = 0.0f;
  object7->f_8 = 0.0f;
  object7->f_c = 0.0f;
  object7->f_10 = 0.0f;
  object7->f_18 = 0.0f;
  object7->f_1c = 0.0f;
  object7->f_20 = 0.0f;
  object7->f_30 = fvalue10 * (fvalue + fvalue2);
  object7->f_0 = fvalue10 * fvalue7;
  object7->f_14 = fvalue9 * fvalue7;
  object7->f_28 = fvalue8 + fvalue8;
  object7->f_34 = fvalue9 * (fvalue3 + fvalue4);
  object7->f_38 = fvalue8 * (fvalue5 + fvalue6);
  object7->f_24 = 0.0f;
  object7->f_2c = 0.0f;
  return;
}
