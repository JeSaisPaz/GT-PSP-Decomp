/* GT PSP EBOOT 0x00258c88 - leaf helper */
#include "r4u_thread.h"

u32 r4u_thread_00258c88(void)
{
  u32 *handle;
  handle = r4u_callee2_00258b28();
  return *handle;
}
