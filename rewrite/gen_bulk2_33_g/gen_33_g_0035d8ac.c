/* GT PSP EBOOT 0x0035d8ac - leaf helper */
#include "gen_bulk2_33_g.h"

s64 gen_33_g_0035d8ac(u32 value, u32 value2, u32 value3, s32 value4, u32 value5)
{
  u32 result;
  s32 result2;
  (void) value2;
  if (((value4 < 1) && (((value4 != 0) || ((-1) < ((s32) value3))) && ((-2) < value4))) && ((value4 != (-1)) || (0x7fffffff < value3)))
  {
    result = gen_callee2_0035d664((void *) ((__UINTPTR_TYPE__) value));
    result2 = gen_callee_0037a88c(result, value3, value5);
    return (s64) result2;
  }
  return -1;
}
