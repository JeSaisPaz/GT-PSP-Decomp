/* GT PSP EBOOT 0x0017b134 - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_0017b134(void *value, Arg1Object_c63447 *value2)
{
  Frame_0017b134 frame;
  s32 state;
  FUN_003304e0(gen_arru8_004f0100);
  FUN_422e_00384f44(frame.slot_1c, (void *) (((u8 *) GT_LOAD_P(void, value2->voidptr_1e4)) + 8));
  FUN_2b5e_00381eb8(value, GT_LOAD_P(u8, frame.slot_1c[0]), frame.slot_1f);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  FUN_0033057c(gen_arru8_004f0100);
  return value;
}
