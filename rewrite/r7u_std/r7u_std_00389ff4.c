/* GT PSP EBOOT 0x00389ff4 - leaf helper */
#include "r7u_std.h"

/* returns the word at 0xc, or a default while it is 0 */
u32 r7u_std_00389ff4(R7uObj_00389ff4_value *value)
{
  u32 result = value->f_c;
  if (result == 0)
    return r7u_callee_002548cc();
  return result;
}
