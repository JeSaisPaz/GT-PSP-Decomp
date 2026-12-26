/* GT PSP EBOOT 0x001e2520 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_onfocusnotify_001e2520(Arg0Object_70a5ee *value, void *object2)
{
  Frame_001e2520 frame;
  s32 offset;
  FUN_001fe218(value, object2);
  value->u32_1d4 = 0xffffffff;
  value->u32_19c = 0xffffffff;
  value->u32_1a0 = 0xffffffff;
  value->u32_1ac = 0xffffffff;
  value->u32_1b0 = 0xffffffff;
  value->u32_1b8 = 0;
  value->u32_1bc = 0xffffffff;
  value->u32_1c8 = 0;
  value->u32_1cc = 0xffffffff;
  value->u32_1c0 = 0;
  value->u32_1c4 = 0xffffffff;
  value->u32_1d0 = 0;
  offset = FUN_192f_001b94dc(value);
  if (offset != 0)
  {
    FUN_70d5_003815e0(((void *) value) + 0x1e0, offset + 0x128);
  }
  FUN_00265b3c(frame.slot_18, gen_str_004a3a1c);
  FUN_00277fd0(value, ((void *) value) + 0x184, frame.slot_18);
  FUN_00265d68(frame.slot_18);
  FUN_00265b3c(frame.slot_1c, gen_str_004a3a2c);
  FUN_00277fd0(value, ((void *) value) + 0x188, frame.slot_1c);
  FUN_00265d68(frame.slot_1c);
  FUN_00265b3c(frame.slot_20, gen_str_004a3a3c);
  FUN_00277fd0(value, ((void *) value) + 0x18c, frame.slot_20);
  FUN_00265d68(frame.slot_20);
  return;
}
