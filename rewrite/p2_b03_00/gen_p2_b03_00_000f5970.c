/* GT PSP EBOOT 0x000f5970 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f5970(VtableObject_p2_b03_00_004bff08 *object, u32 value2)
{
  VtableObject_p2_b03_00_004bff08 *object_ptr;
  s32 state;
  GT_STORE_P(object->ptr_0 , gen_tbl_004bff08);
  object->u32_4 = 0;
  object_ptr = FUN_0035e344(0x18);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004bffd8);
  GT_STORE_P(object_ptr->ptr_4 , gen_tbl_004c0004);
  object_ptr->u32_8 = 0;
  object_ptr->u32_c = 0;
  object_ptr->u32_10 = 0;
  object_ptr->u8_14 = 0;
  GT_STORE_P(object->ptr_8 , object_ptr);
  if ((gen_u8_00572140 == '\0') && ((state = FUN_0036041c(gen_arrs8_00572140), state != 0)))
  {
    GT_STORE_P(gen_ptr_0057214c , (GT_PTR32(void) *) gen_tbl_004c0090);
    FUN_00360494(gen_arru8_00572140);
  }
  GT_STORE_P(object->ptr_c , gen_arru8_0057214c);
  GT_LOAD_P(VtableObject_p2_b03_00_004bff08, object->ptr_8)->u32_10 = value2;
  return;
}
