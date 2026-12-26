/* GT PSP EBOOT 0x002bf81c - conditional getter with suspend lock */
#include "r5_up116.h"
u32 r5_up116_002bf81c(R5Up116_Bf81c *value)
{
  u32 result;
  result = 0;
  up116_callee_003304e0(value->f_18c);
  if (value->f_1b4 != 0)
  {
    result = 1;
    if (value->f_1b5 != 0)
    {
      up116_callee_002bf7c8(value);
      result = up116_callee_002bf6e0(value, &value->f_1b6);
    }
    else if (value->f_0 < 0)
    {
      result = up116_callee_002bf6e0(value, &value->f_1b6);
    }
  }
  up116_callee_0033057c(value->f_18c);
  return result;
}
