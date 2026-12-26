/* GT PSP EBOOT 0x001151dc - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001151dc(Arg0Object_2ea35a *value, void *value2, u32 value3)
{
  LocalView_b04_course_02_001151dc_tmp *object_ptr;
  s32 offset;
  s32 delta;
  s32 state;
  LocalView_b04_course_02_001151dc_tmp5 *item_ptr;
  GT_STORE_P(value->ptr_1f8 , value2);
  value->u32_1fc = value3;
  value->u32_200 = 0;
  FUN_001222ec(GT_LOAD_P(s32, value->ptr_204));
  value->u32_208 = 0;
  state = GT_LOAD_P(LocalView_b04_course_02_001151dc_tmp5, value->ptr_1f8)->s32_20;
  if (state < 1)
  {
    offset = 0;
  }
  else
  {
    item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_001151dc_tmp5, value->ptr_1f8)->voidptr_24);
    if ((GT_LOAD_P(LocalView_b04_course_02_NestedView_001151dc_2, item_ptr->ptr_34)->u32_0 == 100) || ((delta = 0x7c, GT_LOAD_P(LocalView_b04_course_02_NestedView_001151dc_2, item_ptr->ptr_38)->u32_0 == 100)))
    {
      offset = 0;
    }
    else
    {
      offset = 0;
      for (object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_001151dc_tmp, item_ptr->ptr_3c)->voidptr_0); object_ptr != ((void *) 100); object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_001151dc_tmp, object_ptr->ptr_3c)->voidptr_0))
      {
        offset = offset + 1;
        object_ptr = ((void *) item_ptr) + delta;
        delta = delta + 0x7c;
        if (((state <= offset) || (GT_LOAD_P(LocalView_b04_course_02_NestedView_001151dc_2, object_ptr->ptr_34)->u32_0 == 100)) || (GT_LOAD_P(LocalView_b04_course_02_NestedView_001151dc_2, object_ptr->ptr_38)->u32_0 == 100))
          break;
      }

    }
  }
  gen_u8_004ee12c = state == offset;
  return;
}
