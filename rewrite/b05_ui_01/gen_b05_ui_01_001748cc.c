/* GT PSP EBOOT 0x001748cc - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_001748cc(s32 value, u32 value2)
{
  Frame_001748cc frame;
  void *aux_ptr;
  frame.slot_20 = value2;
  thunk_FUN_32e0_00257ab8(frame.slot_1c, &frame.slot_20);
  aux_ptr = FUN_00257c20(0xc, 4);
  if (((void *) (((u8 *) aux_ptr) + 8)) != 0)
  {
    thunk_FUN_00257a78((void *) (((u8 *) aux_ptr) + 8), frame.slot_1c);
  }
  FUN_00358078(aux_ptr, value + 0x184);
  FUN_002579ec(frame.slot_1c);
  return;
}
