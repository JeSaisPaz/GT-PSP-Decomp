/* GT PSP EBOOT 0x000faa94 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000faa94(Arg0Object_d0e8be *object)
{
  LocalView_p2_b03_00_000faa94_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(100);
  object_ptr->u32_30 = 0xffffffff;
  object_ptr->u32_0 = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  object_ptr->u32_c = 0;
  object_ptr->u32_10 = 0;
  object_ptr->u32_14 = 0;
  object_ptr->u32_18 = 0;
  object_ptr->u32_1c = 0;
  object_ptr->u32_20 = 0;
  object_ptr->u32_24 = 0;
  object_ptr->u32_28 = 0;
  object_ptr->u32_2c = 0;
  object_ptr->u32_34 = 0;
  object_ptr->u32_38 = 0;
  object_ptr->u32_3c = 0;
  object_ptr->u32_40 = 0;
  FUN_00332018(((void *) object_ptr) + 0x44, 0, 0x20);
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00572988 == '\0') && ((state = FUN_0036041c(gen_arrs8_00572988), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572990 , (GT_PTR32(void) *) gen_tbl_004c1370);
    FUN_00360494(gen_arru8_00572988);
  }
  GT_STORE_P(object->ptr_4 , gen_arru8_00572990);
  object->u8_9 = 1;
  object->u8_8 = 0;
  object->u8_a = 0;
  object->u8_b = 0;
  object->u8_c = 0;
  thunk_FUN_003304b0(((void *) object) + 0x10);
  return;
}
