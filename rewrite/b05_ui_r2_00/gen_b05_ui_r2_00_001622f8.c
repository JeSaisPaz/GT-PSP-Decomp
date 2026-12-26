/* GT PSP EBOOT 0x001622f8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001622f8(Arg0Object_f6ad57 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  LocalView_b05_ui_r2_00_001622f8_tmp *object_ptr;
  s32 state;
  state = FUN_00162174(value);
  if (state != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001622f8_tmp, value->ptr_80);
    if (value2 == '\0')
    {
      object_ptr->u32_30 = object_ptr->u32_30 & 0xfffffdff;
    }
    else
    {
      object_ptr->u32_30 = object_ptr->u32_30 | 0x80;
      GT_LOAD_P(LocalView_b05_ui_r2_00_001622f8_tmp, value->ptr_80)->u32_30 = GT_LOAD_P(LocalView_b05_ui_r2_00_001622f8_tmp, value->ptr_80)->u32_30 | 0x200;
    }
    value->u32_e4 = value->u32_e4 | 4;
  }
  return;
}
