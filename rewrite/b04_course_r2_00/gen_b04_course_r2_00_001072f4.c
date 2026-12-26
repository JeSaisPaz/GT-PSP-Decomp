/* GT PSP EBOOT 0x001072f4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001072f4(Arg0Object_d81ffe *object)
{
  LocalView_b04_course_r2_00_001072f4_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0035e344(0x18);
  object_ptr->u8_4 = 1;
  object_ptr->u32_0 = 0;
  object_ptr->u32_14 = 0x3cbf258c;
  GT_STORE_P(object_ptr->ptr_8 , gen_tbl_004c17b0);
  object_ptr->u32_c = 0x40333333;
  object_ptr->u32_10 = 0x461c4000;
  GT_STORE_P(object->ptr_0 , object_ptr);
  if ((gen_u8_005729d0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005729d0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005729d8 , (GT_PTR32(void) *) gen_tbl_004c1660);
    FUN_00360494(gen_arru8_005729d0);
  }
  GT_STORE_P(object->ptr_4 , gen_arru8_005729d8);
  return;
}
