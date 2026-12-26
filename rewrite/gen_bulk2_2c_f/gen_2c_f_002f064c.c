/* GT PSP EBOOT 0x002f064c - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002f064c(GenObj_2c_f_arg0_3c18c0 *object)
{
  object->f_4 = 0x42700000;
  object->f_8 = 0x3dcccccd;
  object->f_c = 0x459c4000;
  object->f_10 = 0x3fe38e39;
  GT_STORE_P(object->f_0 , gen_tbl_004d32c0);
  gen_callee_002f02fc(object, 0.0f, 1.0f, 0.0f);
  gen_callee2_002f030c(0.0f, 0.0f, 0.0f, object);
  gen_callee_002f031c(30.0f, 10.0f, 0.0f, object);
  object->f_4c = 0x45abe000;
  object->f_38 = 0x41200000;
  object->f_3c = 0x41000000;
  object->f_40 = 0x3a83126f;
  object->f_44 = 0x3d0f5c29;
  object->f_48 = 0x3f800000;
  return;
}
