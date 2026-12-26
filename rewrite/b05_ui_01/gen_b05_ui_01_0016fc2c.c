/* GT PSP EBOOT 0x0016fc2c - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_0016fc2c(Arg0Object_8e716c *value)
{
  u32 state;
  u32 offset;
  s32 delta;
  s32 status;
  u32 mode;
  s32 flag;
  u64 result;
  if (0 < value->s32_18)
  {
    result = sceKernelGetSystemTimeWide_0032a05c();
    delta = (s32) (((u64) result) >> 0x20);
    offset = (u32) result;
    state = value->s32_18 * 0x411a;
    mode = offset - value->s32_20;
    flag = (delta - value->s32_24) - ((u32) (offset < mode));
    status = ((s32) state) >> 0x1f;
    if (status < flag)
    {
      value->u32_20 = offset;
    }
    else
    {
      if (status != flag)
      {
        return 0;
      }
      if (mode <= state)
      {
        return 0;
      }
      value->u32_20 = offset;
    }
    value->s32_24 = delta;
  }
  return 1;
}
