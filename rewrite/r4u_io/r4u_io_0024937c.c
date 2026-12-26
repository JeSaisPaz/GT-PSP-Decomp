/* GT PSP EBOOT 0x0024937c - leaf helper */
#include "r4u_io.h"

void r4u_io_0024937c(void)
{
  s32 result;
  if (r4u_data_004f28e8 == 0)
  {
    return;
  }
  r4u_callee_00249d4c(r4u_data_004f28e8);
  result = r4u_data_004f28e8;
  r4u_data_004f28e8 = 0;
  r4u_callee_00249308(result);
  r4u_callee2_00360654(result);
  return;
}
