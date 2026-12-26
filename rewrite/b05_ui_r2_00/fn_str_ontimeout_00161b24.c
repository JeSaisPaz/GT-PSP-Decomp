/* GT PSP EBOOT 0x00161b24 - leaf helper */
#include "b05_ui_r2_00.h"
void fn_str_ontimeout_00161b24(s32 value, u32 value2, void *value3)
{
  Frame_00161b24 frame;
  (void) value2;
  FUN_00265b3c(frame.slot_20, gen_str_0049e4b0);
  FUN_3b2c_00277fd0(value3, value + 0x24, frame.slot_20);
  FUN_00265d68(frame.slot_20);
  return;
}
