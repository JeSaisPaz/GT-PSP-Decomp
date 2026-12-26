/* GT PSP EBOOT 0x0038a034 - leaf helper */
#include "r7u_std.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 r7u_std_0038a034(R7uObj_0038a034_value *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return r7u_callee_00282d80();
  return result;
}
