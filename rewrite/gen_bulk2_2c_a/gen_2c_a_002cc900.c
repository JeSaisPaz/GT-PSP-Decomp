/* GT PSP EBOOT 0x002cc900 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cc900(void)
{
  u32 result;
  gen_callee_003168bc(gt_u32_from_ptr((const void *)gen_func_002cc93c));
  result = gen_callee_0032acac(gen_arru8_004b0a18, gt_u32_from_ptr((const void *)gen_func_002cc8d8), 0);
  sceKernelRegisterExitCallback(result);
  return;
}
