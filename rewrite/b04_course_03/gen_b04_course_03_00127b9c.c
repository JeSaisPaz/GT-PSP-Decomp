/* GT PSP EBOOT 0x00127b9c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00127b9c(Arg0Object_fd12ad *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  (void) value2;
  s32 index;
  index = GT_LOAD_P(LocalView_b04_course_03_NestedView_00127b9c_1, value->ptr_260)->s32_98;
  if ((-1) < index)
  {
    if (gen_arru8_004ee948[index] == '\0')
    {
      GT_LOAD_P(LocalView_b04_course_03_NestedView_00127b9c_1, value->ptr_260)->u16_5e = 0;
      GT_LOAD_P(LocalView_b04_course_03_NestedView_00127b9c_1, value->ptr_260)->u16_60 = 0;
    }
    FUN_0031da4c(value, 0, value3, value4, value5, fvalue6);
    GT_STORE_P(value->ptr_6c , (void *) (((u8 *) GT_LOAD_P(LocalView_b04_course_03_NestedView_00127b9c_1, value->ptr_260)) + 0x40));
  }
  return;
}
