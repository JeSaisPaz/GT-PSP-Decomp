/* GT PSP EBOOT 0x00169994 - leaf helper */
#include "g2m_b05.h"
u32 gen_g2m_b05_00169994(u32 *object, void *object2)
{
  Frame_00169994 frame;
  FUN_00165244(&frame.slot_20, object2);
  if (frame.slot_20 == 0)
  {
    FUN_00257b7c(gen_str_0049e880);
  }
  frame.slot_1c = FUN_00164a38(frame.slot_20);
  thunk_FUN_00257ab8(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_4202_002579ec(&frame.slot_20);
}
