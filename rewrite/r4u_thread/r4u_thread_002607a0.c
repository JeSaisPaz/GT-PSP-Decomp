/* GT PSP EBOOT 0x002607a0 - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_002607a0(u32 value, u32 value2)
{
  void *handle;
  handle = r4u_callee_00257c14(0x10);
  r4u_callee_00260754(handle, value, value2);
  return handle;
}
