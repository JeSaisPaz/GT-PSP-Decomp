/* GT PSP EBOOT 0x0017383c - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0017383c(Arg0Object_5c03bc *value, Arg1Object_650583 *object2)
{
  s32 state;
  LocalView_b05_ui_01_0017383c_ptr *object_ptr;
  if ((value->u8_1b4 == '\0') && (value->u8_88 == '\0'))
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_0017383c_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef7c);
    }
    state = GT_LOAD_FN(Vcall_0017383c_1, GT_LOAD_P(Vtable_0017383c_ptr, object_ptr->ptr_0)->ptr_10c)(object_ptr);
    if (state != 0)
    {
      state = gen_data_004f0070 + 1;
      GT_LOAD_P(LocalView_b05_ui_01_0017383c_ptr, object2->ptr_0)->s32_14 = gen_data_004f0070;
      gen_data_004f0070 = state;
      FUN_003304e0(((void *) value) + 0x20);
      FUN_001f95ac(((void *) value) + 0x18, object2);
      FUN_0033057c(((void *) value) + 0x20);
      return;
    }
  }
  return;
}
