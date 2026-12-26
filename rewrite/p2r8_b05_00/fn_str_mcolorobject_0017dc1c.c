/* GT PSP EBOOT 0x0017dc1c - leaf helper */
#include "p2r8_b05_00.h"
void fn_str_mcolorobject_0017dc1c(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_0017dc1c frame;
  LocalView_p2r8_b05_00_0017dc1c_tmp *object_ptr;
  if (value3 == 0)
  {
    FUN_0017a844(&frame.slot_2c, value2);
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
    }
    FUN_002002f4(&frame.slot_28, frame.slot_2c + 0x170);
    if (object != (&frame.slot_28))
    {
      FUN_00257ad8(object, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    FUN_4202_002579ec(&frame.slot_2c);
  }
  else
    if (value3 == 1)
  {
    FUN_001ffe58(&frame.slot_24, value4);
    FUN_0017a844(&frame.slot_30, value2);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0017dc1c_tmp, frame.slot_24);
    if (GT_LOAD_P(LocalView_p2r8_b05_00_NestedView_0017dc1c_1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_0049f400);
      object_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0017dc1c_tmp, frame.slot_24);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f6a8);
    }
    if ((((void *) object_ptr) + 0x20) != ((LocalView_p2r8_b05_00_NestedView_0017dc1c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_NestedView_0017dc1c_1, frame.slot_30)) + 0x170)))
    {
      FUN_001601c4((LocalView_p2r8_b05_00_NestedView_0017dc1c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_NestedView_0017dc1c_1, frame.slot_30)) + 0x170), ((void *) object_ptr) + 0x20);
      GT_LOAD_P(LocalView_p2r8_b05_00_NestedView_0017dc1c_1, frame.slot_30)->u32_180 = object_ptr->u32_30;
    }
    FUN_002579ec(&frame.slot_30);
    FUN_002579ec(&frame.slot_24);
  }
  return;
}
