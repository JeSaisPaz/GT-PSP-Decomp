/* GT PSP EBOOT 0x00384e10 - leaf helper */
#include "gen_bulk2_33_o.h"

void *gen_33_o_00384e10(GenObj_33_o_arg0_8c1e43 *value)
{
  void *handle;
  u32 result;
  result = value->f_c;
  handle = gen_callee_0035e344(0x14);
  gen_callee_00384cd4(handle, result, 0);
  return handle;
}
