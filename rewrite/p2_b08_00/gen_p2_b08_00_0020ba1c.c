/* GT PSP EBOOT 0x0020ba1c - leaf helper */
#include "p2_b08_00.h"
Arg0Object_8c0040 *gen_p2_b08_00_0020ba1c(Arg0Object_8c0040 *object, Arg1Object_533db7 *value2)
{
  Frame_0020ba1c frame;
  s32 state;
  FUN_0031c920(frame.slot_1c, gen_arru8_0048a004);
  state = FUN_0031c968(frame.slot_1c, (value2->u32_60 & 0xffffff) >> 0x14);
  if (state == 0)
  {
    GT_STORE_P(object->ptr_0 , gen_arru8_00570fdc);
  }
  else
  {
    FUN_d690_00381eb8(object, state, frame.slot_20);
  }
  return object;
}
