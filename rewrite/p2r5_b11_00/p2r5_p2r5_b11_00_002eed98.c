/* GT PSP EBOOT 0x002eed98 - leaf helper */
#include "p2r5_b11_00.h"
void p2r5_p2r5_b11_00_002eed98(Arg0Object_a1e551 *object, u32 value2, u32 value3)
{
  LocalView_p2r5_b11_00_002eed98_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0xa8);
  object_ptr->u32_48 = 0;
  object_ptr->u32_44 = 0;
  object_ptr->u32_0 = value2;
  object_ptr->u32_4 = value3;
  object_ptr->u32_18 = 0x3f000000;
  object_ptr->u32_60 = 0x44fa0000;
  object_ptr->u8_54 = 1;
  object_ptr->u32_50 = 0x3f800000;
  object_ptr->u32_40 = 0;
  object_ptr->u32_8 = 0;
  object_ptr->u32_c = 0;
  object_ptr->u32_10 = 0;
  object_ptr->u32_14 = 0;
  object_ptr->u32_1c = 0;
  object_ptr->u32_20 = 0;
  object_ptr->u32_24 = 0;
  object_ptr->u32_34 = 0;
  object_ptr->u8_55 = 1;
  object_ptr->u32_58 = 0x3f800000;
  object_ptr->u32_5c = 0x3f800000;
  object_ptr->u32_38 = 0;
  object_ptr->u32_3c = 0;
  object_ptr->u8_4c = 1;
  object_ptr->u32_a4 = 0;
  object_ptr->u32_28 = 0;
  object_ptr->u32_2c = 0;
  object_ptr->u32_30 = 0;
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00573280 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_00573280), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573288 , (void *) gen_tbl_004d3138);
    FUN_00360494(gen_arru8_00573280);
  }
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_00573288);
  return;
}
