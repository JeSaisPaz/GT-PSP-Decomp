/* GT PSP EBOOT 0x001c9060 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_onfocusnotify_001c9060(Arg0Object_bd68e8 *value, void *object2)
{
  Frame_001c9060 frame;
  FUN_001fe218(value, object2);
  value->u32_1bc = 0xffffffff;
  value->u32_19c = 0xffffffff;
  value->u32_1a8 = 0xffffffff;
  value->u32_1b4 = 0xffffffff;
  value->u32_198 = 0;
  value->u32_1b0 = 0;
  value->u32_1b8 = 0;
  FUN_00265b3c(frame.slot_24, gen_str_004a2918);
  FUN_00277fd0(value, ((void *) value) + 0x17c, frame.slot_24);
  FUN_00265d68(frame.slot_24);
  FUN_00265b3c(frame.slot_28, gen_str_004a2928);
  FUN_00277fd0(value, ((void *) value) + 0x180, frame.slot_28);
  FUN_00265d68(frame.slot_28);
  FUN_00265b3c(frame.slot_2c, gen_str_004a2938);
  FUN_00277fd0(value, &value->s32_184, frame.slot_2c);
  FUN_00265d68(frame.slot_2c);
  if (value->s32_184 == 0)
  {
    FUN_00265b3c(frame.slot_30, gen_str_004a2948);
    FUN_00277fd0(value, &value->s32_184, frame.slot_30);
    FUN_00265d68(frame.slot_30);
  }
  return;
}
