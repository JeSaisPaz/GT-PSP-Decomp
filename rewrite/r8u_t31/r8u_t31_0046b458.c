/* GT PSP EBOOT 0x0046b458 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0046b458(GenObj_t31_arg0_8351fe *value, s32 value2, u32 value3)
{
  s32 offset;
  offset = gen_callee_00374850(value2, 1, value3, GT_LOAD_P(s32, value->f_20));
  if (offset < 1)
  {
    value->f_24 = 0xffffffff;
    return offset;
  }
  value->f_24 = (u32) (*((u8 *) R8U_P(R8U_P((value2 + offset) + (-1)))));
  return offset;
}
