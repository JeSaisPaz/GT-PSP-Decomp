/* GT PSP EBOOT 0x002e1bfc - leaf helper */
#include "p2r7_b11_00.h"
void p2r7_p2r7_b11_00_002e1bfc(Arg0Object_32ad3c *value, u32 value2)
{
  Frame_002e1bfc frame;
  GT_LOAD_FN(Vcall_002e1bfc_1, value->ptr_34)(value, value2);
  frame.slot_44 = GT_LOAD_FN(Vcall_002e1bfc_1, value->ptr_34)(value, 0);
  frame.slot_50 = 0xd;
  frame.slot_48 = 5;
  frame.slot_4c = value2;
  FUN_002e45e8((s32) value->s16_1a, &frame.slot_50);
  return;
}
