/* GT PSP EBOOT 0x0038a064 - leaf helper */
#include "r7u_std.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 r7u_std_0038a064(R7uObj_0038a064_value *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return r7u_callee_001e99e4();
  return result;
}
