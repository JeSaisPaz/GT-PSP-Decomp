/* GT PSP EBOOT 0x0028c644 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_0028c644(Arg0Object_cf4870 *value, s32 value2, Arg2Object_029ec7 *object3)
{
  LocalView_p2_b10_00_0028c644_tmp *object_ptr;
  LocalView_p2_b10_00_0028c644_ptr *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b10_00_0028c644_tmp, value->ptr_30);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ade08);
  }
  item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(LocalView_p2_b10_00_0028c644_ptr, object_ptr->ptr_1c)) + (value2 * 4)))));
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0028c644_1, GT_LOAD_P(Vtable_0028c644_object3, object3->ptr_0)->ptr_8)(object3, ((u32) item_ptr->s32_4) >> 8);
    GT_LOAD_FN(Vcall_0028c644_2, GT_LOAD_P(Vtable_0028c644_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b10_00_0028c644_tmp, value->ptr_30);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ade08);
  }
  GT_STORE_P(*((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(LocalView_p2_b10_00_0028c644_ptr, object_ptr->ptr_1c)) + (value2 * 4))), (void *) object3);
  return;
}
