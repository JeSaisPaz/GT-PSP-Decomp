/* GT PSP EBOOT 0x00418f0c - leaf helper */
#include "p2r8_b16_00.h"
LocalView_p2r8_b16_00_00418f0c_tmp *p2r8_p2r8_b16_00_00418f0c(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_c1d36d *value3, Arg3Object_83a0f2 *object4)
{
  LocalView_p2r8_b16_00_00418f0c_tmp *object_ptr;
  u32 result;
  s32 state;
  if (((value2 != 0) || ((result = 0, ((void *) value3) == (((void *) value) + 4)))) || ((state = FUN_f2f9_00331fd8(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b16_00_NestedView_00418f0c_1, object4->ptr_0)->voidptr_0), GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b16_00_NestedView_00418f0c_1, value3->ptr_10)->voidptr_0)), state < 0)))
  {
    result = 1;
  }
  object_ptr = FUN_7699_00331da0(0x14);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x10))))
  {
    GT_STORE_P(object_ptr->ptr_10 , GT_LOAD_P(LocalView_p2r8_b16_00_NestedView_00418f0c_1, object4->ptr_0));
  }
  FUN_2685_0035b2b8(result, object_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return object_ptr;
}
