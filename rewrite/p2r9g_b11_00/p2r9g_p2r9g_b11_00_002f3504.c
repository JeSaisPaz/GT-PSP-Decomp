/* GT PSP EBOOT 0x002f3504 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f3504(Arg0Object_1c458f *object)
{
  Frame_002f3504 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 offset;
  offset = object->u32_2c;
  frame.slot_20 = (((u64) ((u32) GenLoadLE(&frame.slot_20, 4, 4))) << 32) | ((u32) frame.slot_20);
  if (offset != 0)
  {
    GT_STORE_P(frame.slot_30 , (void *) ((GenCode ) ((__INTPTR_TYPE__) gen_func_002f3420)));
    frame.slot_2c = 0;
    frame.slot_28 = FUN_0043bfd4(offset, offset + (((u32) object->u16_26) * 0xc), &frame.slot_30);
    frame.slot_20 = frame.slot_28;
  }
  GT_STORE_P(frame.slot_40 , (void *) ((GenCode ) ((__INTPTR_TYPE__) gen_func_002f3320)));
  frame.slot_3c = 0;
  FUN_0043bf20(object->u32_1c, object->u32_1c + (((u32) object->u16_16) * 0x20), &frame.slot_40);
  object->u32_0 = 0x54585333;
  return;
}
