/* GT PSP EBOOT 0x00258c60 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00258c60(u32 value)
{
  u32 *handle;
  handle = r4u_callee2_00258b28();
  *handle = value;
  return;
}
