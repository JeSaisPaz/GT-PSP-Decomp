/* GT PSP EBOOT 0x000772ec - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_000772ec(GenObj_sg2_c3_arg0_26f42b *value)
{
  GenFrame_000772ec frame;
  s32 offset;
  gen_callee_3736fa_000770dc(value);
  if (((value != (void *)(__INTPTR_TYPE__)(-0x2c))) && ((offset = 0x18, (((void *) value) + 0x2c) != (((void *) value) + 0x56c))))
  {
    value = ((void *) value) + 0x534;
    do
    {
      gen_callee_e0c334_0038ad98(((void *) value) + 0x1c);
      offset = offset + (-1);
      gen_callee_01936d_0038be44(value->f_10_u32, value->f_14, frame.f_20);
      if (value->f_10 != 0)
      {
        gen_callee_8940b3_00331254(value->f_10);
      }
      gen_callee_e0c334_0038ad98(value);
      value = ((void *) value) + (-56);
    }
    while (offset != 0);
  }
  return;
}
