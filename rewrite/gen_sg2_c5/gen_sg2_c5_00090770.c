/* GT PSP EBOOT 0x00090770 - leaf helper */
#include "gen_sg2_c5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

s32 gen_sg2_c5_00090770(GenObj_sg2_c5_arg0_055bcb *value, u32 value2, u32 *object3)
{
  u32 result;
  s32 offset;
  (void) value2;
  result = gen_callee_3696bf_00094230();
  gen_callee_e5cf48_00332018(object3, 0, result);
  *object3 = value->f_54;
  offset = gen_callee_3696bf_00094230();
  return ((s32)(__INTPTR_TYPE__) object3) + offset;
}
