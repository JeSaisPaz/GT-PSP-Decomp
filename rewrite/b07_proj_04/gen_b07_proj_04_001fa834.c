/* GT PSP EBOOT 0x001fa834 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fa834(Arg0Object_31f1b8 *value, u32 value2)
{
  Frame_001fa834 frame;
  s32 state;
  s32 status;
  FUN_001fcab0(value, value2);
  state = FUN_00164de4(value);
  if (state != 0)
  {
    FUN_00213bd0(frame.slot_20, ((void *) value) + 0x120);
    for (state = value->s32_f4; state != 0; state = FUN_6e44_00164a38(state))
    {
      status = FUN_001fc448(value, state);
      if (status != 0)
      {
        FUN_00213d7c(frame.slot_20, state);
      }
    }

    FUN_00213f08(frame.slot_20, value);
    FUN_00213b68(gt_fpu_from_bits(frame.slot_1c), gt_fpu_from_bits(frame.slot_18), frame.slot_20, value);
  }
  return;
}
