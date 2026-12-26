/* GT PSP EBOOT 0x001b73e8 - leaf helper */
#include "p2_b06_01.h"
u32 *gen_p2_b06_01_001b73e8(u32 *object, u32 value2)
{
  Frame_001b73e8 frame;
  FUN_1eba_00273444(frame.slot_20, gt_ptr_from_u32(value2));
  FUN_001b73a8(object, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  FUN_001b69e4(*object, value2);
  return object;
}
