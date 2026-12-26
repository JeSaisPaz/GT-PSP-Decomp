/* GT PSP EBOOT 0x002c06b8 - leaf helper */
#include "r5u_core.h"

void fn_str_pdiext_sound_mp3handlemax_002c06b8(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      r5u_callee_00438230(r5u_arru32_004fbd10, r5u_str_004b070c, 1);
      r5u_callee_004381b4(r5u_arru32_004fbcf4);
      r5u_callee_003304b0(r5u_arru8_004fbccc);
      r5u_callee_0032ae10(r5u_arru32_004fbcb8, 2, 0x304);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(r5u_arru8_004fbccc);
    r5u_callee_00438274(r5u_arru32_004fbcf4);
    r5u_callee_00438284(r5u_arru32_004fbd10);
    return;
  }
  return;
}
