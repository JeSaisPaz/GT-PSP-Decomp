/* GT PSP EBOOT 0x0035934c - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035934c(GenObj_33_retry_arg0_9eba0d *object)
{
  s32 state;
  void *handle;
  handle = GT_LOAD_P(void, object->f_0);
  state = gen_callee_311373_0035c804(handle, 0xffffffff);
  if ((state == 1) && (handle != 0))
  {
    gen_callee_05cbd0_00358c1c(handle);
    gen_callee_b738e8_00360654(handle);
    return;
  }
  return;
}
