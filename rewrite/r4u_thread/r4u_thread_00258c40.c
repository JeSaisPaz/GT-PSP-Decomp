/* GT PSP EBOOT 0x00258c40 - leaf helper */
#include "r4u_thread.h"

s32 r4u_thread_00258c40(void)
{
  s32 offset;
  offset = r4u_callee_00258b28();
  return offset + 4;
}
