/* GT PSP EBOOT 0x002c602c - leaf helper */
#include "r5u_core.h"

void fn_str_sgxinstrumentfiles_002c602c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      r5u_callee_00438230(r5u_arru32_004fc194, r5u_str_004b0958, 0x40);
      r5u_callee_00438d4c(r5u_arru32_004fc178);
      r5u_callee_003304b0(r5u_arru8_004fc150);
      r5u_callee_0041621c(r5u_arru32_004fc138, r5u_str_004b0978);
      r5u_callee_00438f04(r5u_arru32_004fc120, r5u_str_004b0990);
      r5u_callee_00438f3c(r5u_arru32_004fc114);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(r5u_ptr_004fc114 , r5u_tbl_004d2930);
    r5u_callee_0031bd74(r5u_arru32_004fc114);
    r5u_callee_00438fac(r5u_arru32_004fc120);
    r5u_callee_004162d4(r5u_arru32_004fc138);
    sceKernelDeleteLwMutex(r5u_arru8_004fc150);
    r5u_callee_00438d7c(r5u_arru32_004fc178);
    r5u_callee_00438284(r5u_arru32_004fc194);
    return;
  }
  return;
}
