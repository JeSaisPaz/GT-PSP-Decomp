/* GT PSP EBOOT 0x0042573c - leaf helper */
#include "gen_bulk2_3d_x.h"

s32 gen_3d_x_0042573c(void *value, void *value2)
{
  void *handle;
  void *handle2;
  void *handle3;
  s32 offset;
  handle = gen_callee_004247ac(value, value2);
  handle2 = gen_callee_004255d0(value, value2);
  offset = 0;
  if (handle != handle2)
  {
    handle3 = handle;
    do
    {
      handle3 = gen_callee_0035b100(handle3);
      offset = offset + 1;
    }
    while (handle3 != handle2);
  }
  gen_callee_004246c4(value, handle, handle2);
  return offset;
}
