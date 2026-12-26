/* GT PSP EBOOT 0x00415d2c - leaf helper */
#include "gen_bulk2_3d_r.h"

void *gen_3d_r_00415d2c(GenObj_3d_r_arg0_8c1e43 *value)
{
  void *handle;
  u32 result;
  result = value->f_c;
  handle = gen_callee_0035e344(0x14);
  gen_callee_00415cec(handle, result, 0);
  return handle;
}
