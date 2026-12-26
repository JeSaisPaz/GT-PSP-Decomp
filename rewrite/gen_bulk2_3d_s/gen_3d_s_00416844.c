/* GT PSP EBOOT 0x00416844 - leaf helper */
#include "gen_bulk2_3d_s.h"

void *gen_3d_s_00416844(GenObj_3d_s_arg0_8c1e43 *value)
{
  void *handle;
  u32 result;
  result = value->f_c;
  handle = gen_callee2_0035e344(0x14);
  gen_callee_00380e84(handle, result, 0);
  return handle;
}
