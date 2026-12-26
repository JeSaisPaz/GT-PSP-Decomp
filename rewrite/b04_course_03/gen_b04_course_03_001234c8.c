/* GT PSP EBOOT 0x001234c8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001234c8(Arg0Object_8c55ff *value, Arg1Object_eadd37 *object2)
{
  LocalView_b04_course_03_001234c8_ptr *object_ptr;
  s32 word;
  LocalView_b04_course_03_001234c8_ptr2 *item_ptr;
  if (value->u8_1fcf == '\0')
  {
    item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_001234c8_ptr2, object2->ptr_0)) + (object2->s32_8 * 8));
    value->u32_1fb4 = value->u32_1fa4;
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) (((void *) value) + (item_ptr->s32_0 * 4))) + 0x1f70))));
    GT_STORE_P(value->ptr_1fa4 , (void *) object_ptr);
    GT_LOAD_FN(Vcall_001234c8_1, GT_LOAD_P(Vtable_001234c8_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, item_ptr->s32_4);
    value->u8_1fc5 = 1;
    word = item_ptr->s32_0;
    value->s32_1fac = item_ptr->s32_4;
    value->s32_1fa8 = word;
  }
  return;
}
