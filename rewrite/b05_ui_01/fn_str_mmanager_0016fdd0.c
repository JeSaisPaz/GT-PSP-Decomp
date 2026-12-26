/* GT PSP EBOOT 0x0016fdd0 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mmanager_0016fdd0(Arg0Object_0205bf *value)
{
  Frame_0016fdd0 frame;
  u32 result;
  u64 call_result;
  value->u8_14 = 0;
  FUN_001c5c34(frame.slot_20);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_0049ebe4);
  }
  result = FUN_001c0fd4(frame.slot_20[0]);
  FUN_4202_002579ec(frame.slot_20);
  call_result = sceKernelGetSystemTimeWide_0032a05c();
  value->u64_20 = call_result;
  FUN_001748cc(result, value);
  return;
}
