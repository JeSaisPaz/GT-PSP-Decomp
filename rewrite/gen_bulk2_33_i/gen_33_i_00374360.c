/* GT PSP EBOOT 0x00374360 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00374360(GenObj_33_i_arg0_394910 *object, u16 value2, u16 value3)
{
  object->f_2c = gt_u32_from_ptr((const void *)gen_func_00377898);
  object->f_20 = gt_u32_from_ptr((const void *)gen_func_003776f0);
  object->f_c = value2;
  object->f_e = value3;
  object->f_24 = gt_u32_from_ptr((const void *)gen_func_00377780);
  object->f_28 = gt_u32_from_ptr((const void *)gen_func_00377804);
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  GT_STORE_P(object->f_1c , object);
  return;
}
