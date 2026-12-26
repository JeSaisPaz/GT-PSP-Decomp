/* GT PSP EBOOT 0x00343ce0 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_00343ce0(Arg0Object_c7f058 *value, u32 value2)
{
  u32 result;
  result = 1;
  if (GT_LOAD_FN(Vcall_00343ce0_1, value->ptr_20) != 0)
  {
    result = GT_LOAD_FN(Vcall_00343ce0_1, value->ptr_20)(value2, value->u32_24);
  }
  return result;
}
