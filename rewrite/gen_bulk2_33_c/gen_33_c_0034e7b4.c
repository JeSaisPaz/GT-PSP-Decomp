/* GT PSP EBOOT 0x0034e7b4 - leaf helper */
#include "gen_bulk2_33_c.h"

void *gen_33_c_0034e7b4(u32 value, u32 value2, void *value3)
{
  void *handle;
  (void) value;
  handle = gen_callee_00355ac8(value2);
  if ((handle != 0) && (value3 != 0))
  {
    gen_callee2_00375a88(handle, value3, value2);
  }
  return handle;
}
