/* GT PSP EBOOT 0x001b130c - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b130c(Arg0Object_e0cdc2 *value, u32 value2)
{
  u8 word;
  s32 state;
  u32 status;
  LocalView_p2_b06_00_001b130c_ptr *object_ptr;
  if ((value->u32_60 & 0x40000) != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b130c_ptr, value->ptr_84);
    word = 1;
    if (object_ptr != 0)
    {
      do
      {
        state = GT_LOAD_FN(Vcall_001b130c_1, GT_LOAD_P(Vtable_001b130c_ptr, object_ptr->ptr_0)->ptr_1ac)(object_ptr, value2);
        if (state == 0)
        {
          word = 0;
        }
        else
        {
          GT_LOAD_FN(Vcall_001b130c_2, GT_LOAD_P(Vtable_001b130c_ptr, object_ptr->ptr_0)->ptr_1b8)(object_ptr);
        }
        object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b130c_ptr, object_ptr->ptr_54);
      }
      while (object_ptr != 0);
      if (!word)
      {
        return 0;
      }
    }
    if ((value->u32_94 == 0) || ((status = value->s32_9c + 1, value->u32_9c = status, status < value->u32_94)))
    {
      FUN_001b127c(value);
      return 0;
    }
  }
  return 1;
}
