/* GT PSP EBOOT 0x001fbcdc - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_mcompositeactor_001fbcdc(u8 *object, void *object2)
{
  Frame_001fbcdc frame;
  FUN_001fb65c(frame.slot_1c, object2);
  if (GT_LOAD_P(LocalView_b07_proj_04_NestedView_001fbcdc_1, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a4a30);
  }
  FUN_00281b1c(&frame.slot_20, GT_LOAD_P(LocalView_b07_proj_04_NestedView_001fbcdc_1, frame.slot_1c[0])->u32_80);
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_70d5_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_002579ec(frame.slot_1c);
}
