/* GT PSP EBOOT 0x00376340 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_00376340(u32 value, Arg1Object_90d840 *object2)
{
  u8 word;
  s32 state;
  u32 status;
  u8 data_word;
  state = object2->u32_8 + (-1);
  object2->u32_8 = state;
  data_word = (u8) value;
  if ((-1) < state)
  {
    GT_LOAD_P(LocalView_p2_b13_01_NestedView_00376340_1, object2->ptr_0)->u8_0 = data_word;
    word = GT_LOAD_P(LocalView_p2_b13_01_NestedView_00376340_1, object2->ptr_0)->u8_0;
    GT_STORE_P(object2->ptr_0 , GT_LOAD_P(LocalView_p2_b13_01_NestedView_00376340_1, object2->ptr_0) + 1);
    return (u32) word;
  }
  if (((s32) object2->u32_18) <= state)
  {
    value = 10;
    GT_LOAD_P(LocalView_p2_b13_01_NestedView_00376340_1, object2->ptr_0)->u8_0 = data_word;
    status = (u32) GT_LOAD_P(LocalView_p2_b13_01_NestedView_00376340_1, object2->ptr_0)->u8_0;
    if (status != 10)
    {
      GT_STORE_P(object2->ptr_0 , GT_LOAD_P(LocalView_p2_b13_01_NestedView_00376340_1, object2->ptr_0) + 1);
      return status;
    }
  }
  status = FUN_0037c324(value, object2);
  return status;
}
