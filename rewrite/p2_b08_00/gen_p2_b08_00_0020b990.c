/* GT PSP EBOOT 0x0020b990 - leaf helper */
#include "p2_b08_00.h"
Arg0Object_8c0040 *gen_p2_b08_00_0020b990(Arg0Object_8c0040 *object, Arg1Object_224fe8 *value2)
{
  Frame_0020b990 frame;
  s32 state;
  FUN_0031c920(frame.slot_1c, gen_arru8_0048a004);
  state = FUN_0031c968(frame.slot_1c, value2->u8_63 & 0xf);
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
