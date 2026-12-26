/* GT PSP EBOOT 0x00298778 - invoke sound entry callback when present */
#include "r5u_b1.h"

u32 r5u_b1_00298778(void *object, u32 value2, u32 value3)
{
  R5uB1Fn_00298778 handler;
  handler = r5u_callee_0029870c(object, value2);
  if (handler != 0)
  {
    handler(value3);
  }
  return (u8) (handler != 0);
}
