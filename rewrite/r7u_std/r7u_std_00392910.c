/* GT PSP EBOOT 0x00392910 - leaf helper */
#include "r7u_std.h"

void *r7u_std_00392910(void *value, void *value2, void *value3)
{
  void *tmp;
  if (value != value2)
  {
    do
    {
      tmp = value + 4;
      if (value3 != 0)
      {
        r7u_callee_0039032c(value3, value);
      }
      value3 = value3 + 4;
      value = tmp;
    }
    while (value2 != tmp);
  }
  return value3;
}
