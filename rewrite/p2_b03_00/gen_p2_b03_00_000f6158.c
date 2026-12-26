/* GT PSP EBOOT 0x000f6158 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f6158(Arg0Object_2c61b5 *object, u32 value2)
{
  LocalView_p2_b03_00_000f6158_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0x20);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004c00c0);
  object_ptr->u32_c = 0;
  object_ptr->u32_8 = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_10 = 0;
  object_ptr->u32_18 = 0;
  object_ptr->u32_14 = 0;
  object_ptr->u32_1c = value2;
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_00572150 == '\0') && ((state = FUN_0036041c(gen_arrs8_00572150), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572158 , (GT_PTR32(void) *) gen_tbl_004c00e0);
    FUN_00360494(gen_arru8_00572150);
  }
  GT_STORE_P(object->ptr_4 , gen_arru8_00572158);
  return;
}
