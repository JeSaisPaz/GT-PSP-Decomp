/* GT PSP EBOOT 0x0009e364 - leaf helper */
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

u32 gen_sg2_c5_0009e364(GenObj_sg2_c5_arg0_bb4499 *value, s32 value2)
{
  s32 offset;
  s32 offset2;
  offset2 = value->f_c;
  offset = (s32) (*((s8 *)(__INTPTR_TYPE__) (offset2 + value2)));
  if (offset != (-1))
  {
    *((u8 *)(__INTPTR_TYPE__) (offset2 + offset)) = 0xff;
    gen_callee_c11e4d_0009e274(value->f_4 + (offset * 0x7c));
    offset2 = value->f_c;
  }
  *((u8 *)(__INTPTR_TYPE__) (value2 + offset2)) = 0xff;
  return gen_callee_c11e4d_0009e274(value->f_4 + (value2 * 0x7c));
}
