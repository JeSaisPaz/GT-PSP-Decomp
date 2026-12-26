/* GT PSP EBOOT 0x003d6ff4 - leaf helper */
#include "gen_bulk2_3d_a.h"

void *gen_3d_a_003d6ff4(GenObj_3d_a_arg0_8c1e43 *value)
{
  void *handle;
  u32 result;
  result = value->f_c;
  handle = gen_callee_0035e344(0x14);
  gen_callee_003d6fb4(handle, result, 0);
  return handle;
}
