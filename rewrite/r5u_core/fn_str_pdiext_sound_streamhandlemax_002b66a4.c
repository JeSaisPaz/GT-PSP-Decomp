/* GT PSP EBOOT 0x002b66a4 - leaf helper */
#include "r5u_core.h"

void fn_str_pdiext_sound_streamhandlemax_002b66a4(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      r5u_callee_00438230(r5u_arru32_004fba70, r5u_str_004b032c, 4);
      r5u_callee_004381b4(r5u_arru32_004fba54);
      r5u_callee_003304b0(r5u_arru8_004fba2c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(r5u_arru8_004fba2c);
    r5u_callee_00438274(r5u_arru32_004fba54);
    r5u_callee_00438284(r5u_arru32_004fba70);
    return;
  }
  return;
}
