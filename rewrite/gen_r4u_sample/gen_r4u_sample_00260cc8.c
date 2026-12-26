/* GT PSP EBOOT 0x00260cc8 - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r4u_sample_00260cc8(u32 value)
{
  void *handle;
  handle = gen_callee_00257c14(0xc);
  gen_callee_00260ca4(handle, value);
  return handle;
}
