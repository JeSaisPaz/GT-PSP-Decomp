/* GT PSP EBOOT 0x0023c64c - leaf helper */
#include "p2r7_b08_00.h"
u32 p2r7_p2r7_b08_00_0023c64c(u32 value, Arg1Object_d51745 *value2, u32 value3)
{
  Frame_0023c64c frame;
  u32 result;
  s32 state;
  result = GT_LOAD_FN(Vcall_0023c64c_1, value2->ptr_14)(value2->u16_1a, value3, 4);
  FUN_d690_00381eb8(frame.slot_1c, result, frame.slot_1f);
  FUN_815e_002692d4(value, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  return value;
}
