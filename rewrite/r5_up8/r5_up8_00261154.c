/* GT PSP EBOOT 0x00261154 - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up8_00261154(u32 value)
{
  u32 result;
  result = gen_callee_cc929d_00257c14(0xc);
  gen_callee_8f8a4d_00261128(result, value);
  return result;
}
