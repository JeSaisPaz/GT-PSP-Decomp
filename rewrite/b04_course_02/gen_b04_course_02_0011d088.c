/* GT PSP EBOOT 0x0011d088 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011d088(Arg0Object_35392b *value)
{
  Vtable_0011d088_tmp *object_ptr;
  LocalView_b04_course_02_0011d088_tmp2 *item_ptr;
  void *cursor;
  void *scan_ptr;
  void *walk_ptr;
  s32 offset;
  if (GT_LOAD_P(LocalView_b04_course_02_NestedView_0011d088_1, value->ptr_c)->s32_244 == 0)
  {
    value->u32_10 = 0;
    value->u32_1c = 0;
    value->u32_14 = 0;
    value->u32_18 = 0;
    value->u32_20 = 0;
    value->u32_2c = 0;
    value->u32_24 = 0;
    value->u32_28 = 0;
    value->u32_30 = 0;
    value->u32_3c = 0;
    value->u32_34 = 0;
    value->u32_38 = 0;
  }
  offset = 0;
  object_ptr = GT_LOAD_P(void, value->voidptr_40);
  item_ptr = (void *) value;
  cursor = &value->voidptr_40;
  scan_ptr = ((void *) value) + 0xc4;
  walk_ptr = ((void *) value) + 0x148;
  while (1)
  {
    offset = offset + 1;
    GT_LOAD_FN(Vcall_0011d088_1, object_ptr->ptr_10)(0.0f, cursor);
    GT_LOAD_FN(Vcall_0011d088_1, GT_LOAD_P(Vtable_0011d088_obj1, ((LocalView_b04_course_02_0011d088_obj1 *) (((void *) item_ptr) + 0xc4))->ptr_0)->ptr_10)(0.0f, scan_ptr);
    GT_LOAD_FN(Vcall_0011d088_1, GT_LOAD_P(Vtable_0011d088_obj2, ((LocalView_b04_course_02_0011d088_obj2 *) (((void *) item_ptr) + 0x148))->ptr_0)->ptr_10)(0.0f, walk_ptr);
    if (offset == 3)
      break;
    object_ptr = GT_LOAD_P(void, item_ptr->voidptr_6c);
    item_ptr = ((void *) item_ptr) + 0x2c;
    cursor = cursor + 0x2c;
    scan_ptr = scan_ptr + 0x2c;
    walk_ptr = walk_ptr + 0x2c;
  }

  value->u8_1d0 = 1;
  value->u32_1cc = 5;
  return;
}
