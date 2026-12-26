/* GT PSP EBOOT 0x003dff0c - leaf helper */
#include "p2_b15_00.h"
u32 gen_p2_b15_00_003dff0c(Arg0Object_1ddc78 *value, s32 value2, s32 value3)
{
  LocalView_p2_b15_00_003dff0c_ptr *object_ptr;
  u32 word;
  object_ptr = FUN_0035e344(0x1c);
  word = 0;
  if (object_ptr != 0)
  {
    object_ptr->s32_14 = value2;
    object_ptr->s32_18 = value3;
    object_ptr->s32_c = 0;
    object_ptr->s32_10 = 0;
    FUN_003304e0(((void *) value) + 0xc);
    GT_STORE_P(object_ptr->ptr_0 , (void *) (&value->ptr_4));
    object_ptr->s32_4 = 0;
    GT_STORE_P(object_ptr->ptr_8 , GT_LOAD_P(LocalView_p2_b15_00_003dff0c_ptr, value->ptr_4));
    if (GT_LOAD_P(LocalView_p2_b15_00_003dff0c_ptr, value->ptr_4) != 0)
    {
      GT_STORE_P(GT_LOAD_P(LocalView_p2_b15_00_003dff0c_ptr, value->ptr_4)->ptr_4 , object_ptr);
    }
    GT_STORE_P(value->ptr_4 , object_ptr);
    FUN_0033057c(((void *) value) + 0xc);
    word = 1;
  }
  return word;
}
