/* GT PSP EBOOT 0x001d17ec - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mkeypressevent_001d17ec(u32 *object, void *object2)
{
  Frame_001d17ec frame;
  FUN_001d17ac(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d17ec_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a2db0);
  }
  FUN_00281b1c(frame.slot_1c, ((u8) GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d17ec_1, frame.slot_20)->s8_3c) != '\0');
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(&frame.slot_20);
}
