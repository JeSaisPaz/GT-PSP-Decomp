/* GT PSP EBOOT 0x0008920c - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_0008920c(Arg0Object_0b8e38 *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  Frame_0008920c frame;
  LocalView_p3_alclean_01_0008920c_ptr *object_ptr;
  u32 result;
  LocalView_p3_alclean_01_0008920c_tmp2 *item_ptr;
  item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_01_0008920c_tmp2, value->ptr_4)->voidptr_630);
  if (item_ptr != 0)
  {
    object_ptr = FUN_91c7_0009014c(GT_LOAD_P(LocalView_p3_alclean_01_0008920c_ptr, value->ptr_c));
    if (object_ptr->s32_0 != 9)
    {
      result = value->u32_18;
      goto label_1;
    }
    if (object_ptr->s32_4 <= item_ptr->s32_1c)
    {
      item_ptr = FUN_f2d4_000d6788(GT_LOAD_P(LocalView_p3_alclean_01_0008920c_tmp2, value->ptr_4), value3);
      FUN_00089088(value, value2, value3, item_ptr->u32_74, 1);
      return;
    }
  }
  result = value->u32_18;
  label_1:
  frame.slot_c0[0] = 0xe;

  frame.slot_b8 = value3;
  frame.slot_b4 = value4;
  frame.slot_b0 = value5;
  FUN_650c_0008f6a4(result, frame.slot_c0);
  return;
}
