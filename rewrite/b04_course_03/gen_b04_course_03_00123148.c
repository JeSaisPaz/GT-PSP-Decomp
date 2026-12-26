/* GT PSP EBOOT 0x00123148 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123148(Arg0Object_225a5b *value, s32 value2)
{
  u32 word;
  LocalView_b04_course_03_00123148_ptr *object_ptr;
  if (value->u8_1fcf == '\0')
  {
    word = *((u32 *) (((u8 *) (((void *) value) + (value2 * 4))) + 0x1f70));
    value->u32_1fb4 = value->u32_1fa4;
    value->u32_1fa4 = word;
    object_ptr = FUN_00123120(value);
    GT_LOAD_FN(Vcall_00123148_1, GT_LOAD_P(Vtable_00123148_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
    value->u32_1fac = 0;
    value->s32_1fa8 = value2;
    if (value2 == 0)
    {
      object_ptr = FUN_00123120(value);
      GT_LOAD_FN(Vcall_00123148_2, GT_LOAD_P(Vtable_00123148_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, 0);
    }
    value->s32_1fb8 = value2;
    value->u32_1fc8 = 0;
    value->u8_1fc5 = 1;
  }
  return;
}
