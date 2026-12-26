/* GT PSP EBOOT 0x00258c14 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00258c14(void *value)
{
  u32 result;
  result = r4u_callee_00258b28();
  r4u_callee_0029ff44(result, value);
  return;
}
