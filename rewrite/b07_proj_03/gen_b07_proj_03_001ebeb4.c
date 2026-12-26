/* GT PSP EBOOT 0x001ebeb4 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ebeb4(Arg0Object_533db7 *value, void *object2)
{
  (void) object2;
  Frame_001ebeb4 frame;
  FUN_1eba_003815e0(((void *) value) + 0x238, object2);
  thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x240) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(((void *) value) + 0x240, frame.slot_20[0]);
  }
  FUN_002579ec(frame.slot_20);
  value->u32_60 = value->u32_60 & 0xffffff7f;
  return;
}
