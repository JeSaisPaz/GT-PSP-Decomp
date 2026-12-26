/* GT PSP EBOOT 0x001f8d60 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f8d60(Arg0Object_43b08d *object, u32 value2)
{
  Frame_001f8d60 frame;
  s32 state;
  FUN_001b7804(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c3808);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c39a4);
  FUN_d690_00381eb8(((void *) object) + 0x64, value2, frame.slot_1e);
  thunk_FUN_d970_00257ab8(((void *) object) + 0x68, gen_arrs32_004f2ed8);
  FUN_d690_00381eb8(frame.slot_1c, value2, &frame.slot_1f);
  FUN_001f8a70(object, frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c[0]) + (-0xc), &frame.slot_20);
  }
  return;
}
