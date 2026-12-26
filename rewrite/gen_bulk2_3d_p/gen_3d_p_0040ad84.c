/* GT PSP EBOOT 0x0040ad84 - leaf helper */
#include "gen_bulk2_3d_p.h"

void *gen_3d_p_0040ad84(u32 value, u32 value2, void *value3)
{
  void *handle;
  (void) value;
  handle = gen_callee2_00257c20(0xc, 4);
  if ((((void *) handle) + 8) != 0)
  {
    gen_callee_001f9ac8(((void *) handle) + 8, value3);
  }
  gen_callee_00358078(handle, value2);
  return handle;
}
