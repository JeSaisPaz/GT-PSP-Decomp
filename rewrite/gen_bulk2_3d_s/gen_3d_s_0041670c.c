/* GT PSP EBOOT 0x0041670c - leaf helper */
#include "gen_bulk2_3d_s.h"

void *gen_3d_s_0041670c(GenObj_3d_s_arg0_fc58b7 *value)
{
  void *handle;
  u32 result;
  result = value->f_c;
  handle = gen_callee2_0035e344(0x14);
  gen_callee_00415cec(handle, result, value->f_18);
  return handle;
}
