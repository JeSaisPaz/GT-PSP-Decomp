/* GT PSP EBOOT 0x00260a4c - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_00260a4c(u32 value, u32 value2)
{
  void *handle;
  handle = r4u_callee_00257c14(0x10);
  r4u_callee_00260a00(handle, value, value2);
  return handle;
}
