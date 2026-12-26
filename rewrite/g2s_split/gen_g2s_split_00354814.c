/* GT PSP EBOOT 0x00354814 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00354814(Arg0Object_623a45 *value, u32 value2)
{
  u32 state;
  u32 status;
  u32 mode;
  mode = value->u32_70;
  state = value2 & value->u32_48;
  status = mode | value2;
  if (value2 == state)
  {
    if (mode != status)
    {
      value->u32_70 = status;
      value->u32_6c = value->u32_6c | 1;
    }
  }
  else
  {
    value->u32_48 = value2 | value->u32_48;
    value->u32_6c = value->u32_6c | 1;
    value->u32_44 = value->u32_44 | (value2 ^ state);
    value->u32_70 = status;
  }
  return mode;
}
