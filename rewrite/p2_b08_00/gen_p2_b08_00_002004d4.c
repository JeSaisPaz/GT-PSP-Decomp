/* GT PSP EBOOT 0x002004d4 - leaf helper */
#include "p2_b08_00.h"
void *gen_p2_b08_00_002004d4(void *value, u32 value2)
{
  Frame_002004d4 frame;
  FUN_1eba_002002f4(frame.slot_20, value2);
  thunk_FUN_00257a78(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
