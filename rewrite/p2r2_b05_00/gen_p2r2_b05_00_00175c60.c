/* GT PSP EBOOT 0x00175c60 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_00175c60(Arg0Object_c63842 *value)
{
  Frame_00175c60 frame;
  LocalView_p2r2_b05_00_00175c60_ptr *object_ptr;
  LocalView_p2r2_b05_00_00175c60_ptr2 *item_ptr;
  s32 offset;
  if (value->u8_198 != '\0')
  {
    thunk_FUN_00257ab8(frame.slot_28, gen_arrs32_004f2ed8);
    FUN_00272aa0(&frame.slot_24);
    frame.slot_30 = FUN_73c9_00173260(value);
    thunk_FUN_6c6e_001a7244(&frame.slot_2c, &frame.slot_30);
    if ((&frame.slot_24) != (&frame.slot_2c))
    {
      FUN_00257ad8(&frame.slot_24, frame.slot_2c);
    }
    FUN_002579ec(&frame.slot_2c);
    item_ptr = ((void *) value) + 0x19c;
    offset = 0;
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00175c60_ptr, item_ptr->ptr_0);
    while (1)
    {
      offset = offset + 1;
      item_ptr = ((void *) item_ptr) + 4;
      if (object_ptr != 0)
      {
        GT_LOAD_FN(Vcall_00175c60_1, GT_LOAD_P(Vtable_00175c60_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_28, 1, &frame.slot_24);
      }
      if (offset == 4)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00175c60_ptr, item_ptr->ptr_0);
    }

    FUN_002579ec(&frame.slot_24);
    FUN_002579ec(frame.slot_28);
  }
  return;
}
