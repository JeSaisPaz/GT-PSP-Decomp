/* GT PSP EBOOT 0x001eed40 - leaf helper */
#include "b07_proj_03.h"
u32 fn_str_mframeimageface_001eed40(u8 *object, void *object2)
{
  Frame_001eed40 frame;
  u32 result;
  FUN_001ee518(frame.slot_1c, object2);
  if (frame.slot_1c[0] == 0)
  {
    FUN_00257b7c(gen_str_004a4158);
  }
  result = FUN_001ed75c(frame.slot_1c[0]);
  FUN_cf73_002692d4(&frame.slot_20, result);
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_70d5_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_4202_002579ec(frame.slot_1c);
}
