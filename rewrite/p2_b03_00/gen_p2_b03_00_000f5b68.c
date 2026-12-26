/* GT PSP EBOOT 0x000f5b68 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f5b68(VtableObject_p2_b03_00_004bffa0 *object, u32 value2)
{
  VtableObject_p2_b03_00_004bffa0 *object_ptr;
  VtableObject_p2_b03_00_004bffa0 *item_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004bff38);
  object->u32_4 = 0;
  object_ptr = FUN_0035e344(0x4c);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004bff68);
  item_ptr = ((void *) object_ptr) + 0x1c;
  offset = 3;
  GT_STORE_P(object_ptr->ptr_4 , gen_tbl_004bffa0);
  GT_STORE_P(object_ptr->ptr_18 , gen_tbl_004bffbc);
  object_ptr->u32_8 = 0;
  object_ptr->u32_c = 0;
  object_ptr->u32_10 = 0;
  object_ptr->u8_14 = 0;
  do
  {
    offset = offset + (-1);
    item_ptr->u32_0 = 0;
    item_ptr->u32_4 = 0;
    item_ptr->u32_8 = 0;
    item_ptr = ((void *) item_ptr) + 0xc;
  }
  while (offset != 0);
  FUN_003182bc(((void *) object_ptr) + 0x40);
  GT_STORE_P(object->ptr_8 , object_ptr);
  if ((gen_u8_00572138 == '\0') && ((offset = FUN_0036041c(gen_arrs8_00572138), offset != 0)))
  {
    GT_STORE_P(gen_ptr_00572148 , (GT_PTR32(void) *) gen_tbl_004c0060);
    FUN_00360494(gen_arru8_00572138);
  }
  GT_STORE_P(object->ptr_c , gen_arru8_00572148);
  GT_LOAD_P(VtableObject_p2_b03_00_004bffa0, object->ptr_8)->u32_10 = value2;
  return;
}
