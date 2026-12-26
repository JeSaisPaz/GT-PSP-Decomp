/* GT PSP EBOOT 0x0020fbe0 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020fbe0(Arg0Object_3f18be *value)
{
  u8 *value_bytes = (u8 *) value;
  Frame_0020fbe0 frame;
  u8 word;
  u8 result;
  s32 state;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  temp_ptr = ((void *) value) + 0x240;
  aux_ptr = ((void *) value) + 0x10;
  result = 0;
  while (1)
  {
    FUN_0020f69c(value, 0);
    FUN_00330888(aux_ptr);
    value->u8_1f9 = result;
    value->u8_40 = 0;
    FUN_00324c04(aux_ptr);
    value->u8_1f9 = 0;
    FUN_b73d_00330b24(aux_ptr);
    if (value->u8_41 != '\0')
      break;
    FUN_0020f604(value, 0);
    FUN_00330888(aux_ptr);
    FUN_00215ae4(((void *) value) + 0x178, ((void *) value) + 0x140);
    value->u32_1c4 = 0;
    call_ptr = &value->s32_1a0;
    value->u32_1c0 = 0;
    value->u32_60 = 0;
    value->u32_64 = 0;
    value->u32_68 = 0;
    word = value->u8_18d;
    value->u8_18d = 0;
    value->u32_c = 1;
    FUN_b73d_00330b24(aux_ptr);
    FUN_00215a9c(((void *) value) + 0x178, frame.slot_a0, 0x80);
    if ((value->s32_1a0 == 0) || (value->s32_1a4 == 0))
    {
      call_ptr = 0;
      result = value->u8_18e;
    }
    else
    {
      result = value->u8_18e;
    }
    FUN_002c8ca0(temp_ptr, result);
    FUN_002c9ef0(temp_ptr, frame.slot_a0, call_ptr);
    state = FUN_002c8ca8(temp_ptr);
    if ((state != 0) && ((state = FUN_0020f69c(value, 2), state != 0)))
    {
      thunk_FUN_002c8cb4(temp_ptr);
      FUN_002ca9dc(temp_ptr, 0, (Arg0Object_3f18be *) (value_bytes + 0x5c), value->u32_1bc);
      FUN_002c8dfc(temp_ptr, 0, value->u32_48, value->u32_4c);
      state = FUN_002c8c60(temp_ptr, value->u32_784);
      if (state != 0)
      {
        FUN_002cab40(temp_ptr, value->u32_784, (Arg0Object_3f18be *) (value_bytes + 0xa0), 0x2000);
        FUN_002c8c50(temp_ptr, value->u32_784, word ^ 1);
        result = FUN_002c8c60(temp_ptr, value->u32_784);
        value->u8_18d = result;
      }
      FUN_00330888(aux_ptr);
      FUN_c667_002c9174(value->f32_190, temp_ptr);
      FUN_0020f654(value, 1);
      FUN_b73d_00330b24(aux_ptr);
      FUN_0020f604(value, 1);
      FUN_00324c44((Arg0Object_3f18be *) (value_bytes + 0x200));
      thunk_FUN_002ca6e0(temp_ptr);
      FUN_0020f654(value, 0);
    }
    FUN_0020f69c(value, 3);
    FUN_002c9d14(temp_ptr);
    result = 1;
  }

  return;
}
