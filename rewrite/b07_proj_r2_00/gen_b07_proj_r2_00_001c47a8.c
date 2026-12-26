/* GT PSP EBOOT 0x001c47a8 - leaf helper */
#include "b07_proj_r2_00.h"
Arg0Object_8c0040 *gen_b07_proj_r2_00_001c47a8(Arg0Object_8c0040 *object, Arg1Object_fb4944 *value2, u32 value3)
{
  Frame_001c47a8 frame;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_arru8_00570fdc);
  frame.slot_20[0] = value3;
  offset = FUN_003fc80c(value2->s32_2c + 0x18, frame.slot_20);
  if (offset != (value2->s32_2c + 0x1c))
  {
    FUN_70d5_003815e0(object, offset + 0x14);
  }
  return object;
}
