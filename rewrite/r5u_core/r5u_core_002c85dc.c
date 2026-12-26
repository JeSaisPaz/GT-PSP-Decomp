/* GT PSP EBOOT 0x002c85dc - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c85dc(s32 value)
{
  s32 state;
  r5u_callee3_00330888(value + 0x60);
  state = sceUtilityMsgDialogAbort();
  r5u_callee3_00330b24(value + 0x60);
  return (u8) (state == 0);
}
