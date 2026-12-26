/* GT PSP EBOOT 0x001fa57c - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fa57c(Arg0Object_31f1b8 *value, u32 value2)
{
  Frame_001fa57c frame;
  s32 state;
  s32 status;
  state = FUN_001633f4(value);
  if (state != 0)
  {
    FUN_00213c48(frame.slot_30, ((void *) value) + 0x120);
    FUN_002140cc(frame.slot_30, value);
    for (state = value->s32_f4; state != 0; state = FUN_6e44_00164a38(state))
    {
      status = FUN_001fc448(value, state);
      if (status != 0)
      {
        FUN_00214494(frame.slot_30, state);
      }
    }

  }
  FUN_001fdc30(value, value2);
  return;
}
