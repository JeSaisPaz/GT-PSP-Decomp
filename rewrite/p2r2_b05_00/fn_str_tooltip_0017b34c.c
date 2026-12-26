/* GT PSP EBOOT 0x0017b34c - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_tooltip_0017b34c(void *value, Arg1Object_9eba0d *object2)
{
  Frame_0017b34c frame;
  u32 result;
  s32 state;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))) == 0)
  {
    return;
  }
  FUN_003eaed0(frame.slot_28, gen_str_0049f69c, object2);
  result = FUN_dcc1_001b94dc(value);
  state = FUN_00164668(result, (void *) (((u8 *) value) + 0x1e0), frame.slot_28);
  if (state == 0)
  {
    FUN_0017b1d8(value, object2, frame.slot_2e);
  }
  else
  {
    FUN_70d5_00381eb8(&frame.slot_2c, state, &frame.slot_2e);
    FUN_6c6e_0017b1d8(value, &frame.slot_2c);
    if ((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_2f);
      }
    }
  }
  if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), &frame.slot_30);
  }
  return;
}
