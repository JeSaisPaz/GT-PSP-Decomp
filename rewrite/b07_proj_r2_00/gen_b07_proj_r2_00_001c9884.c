/* GT PSP EBOOT 0x001c9884 - leaf helper */
#include "b07_proj_r2_00.h"
Arg0Object_8c0040 *gen_b07_proj_r2_00_001c9884(Arg0Object_8c0040 *object, Arg1Object_30b5b8 *value2)
{
  Frame_001c9884 frame;
  s32 state;
  FUN_0031c920(frame.slot_1c, gen_arru8_00488cc4);
  state = FUN_0031c968(frame.slot_1c, (value2->u32_14c & 0x7f) >> 6);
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
