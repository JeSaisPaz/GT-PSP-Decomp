/* GT PSP EBOOT 0x004164b8 - leaf helper */
#include "p2_b16_00.h"
#include "../include/gt_fpu.h"
void gen_p2_b16_00_004164b8(float value_f, Arg1Object_aae834 *object2, u32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  FUN_0041647c(object2, value3, 1);
  object2->u32_18 = value;
  GT_STORE_P(object2->ptr_0 , gen_tbl_004cddd0);
  return;
}
