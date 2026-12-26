/* GT PSP EBOOT 0x002d4464 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002d4464(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_002d4464 frame;
  frame.slot_1c = value2;
  frame.slot_18 = value3;
  frame.slot_14 = value4;
  frame.slot_10 = value5;
  frame.slot_c = value6;
  frame.slot_8 = value7;
  frame.slot_4 = value8;
  FUN_003333ec(frame.slot_430, value, &frame.slot_1c);
  GT_LOAD_FN(FnPtr_002d4464_gen_ptr_004dbb30, gen_ptr_004dbb30)(frame.slot_430);
  return;
}
