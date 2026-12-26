/* GT PSP EBOOT 0x0001d9f8 - leaf helper */
#include "gen_sg2_b1.h"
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

void gen_sg2_b1_0001d9f8(GenObj_sg2_b1_arg0_c58012 *object, void *value2)
{
  GenFrame_0001d9f8 frame;
  u32 offset;
  u32 offset2;
  s32 offset3;
  offset = gen_callee_44d0b5_0001d2d0(value2);
  offset3 = object->f_4;
  offset2 = (offset3 - object->f_0) >> 1;
  frame.f_20[0] = 0;
  if (offset < offset2)
  {
    gen_callee_c9fe66_00386828(object, object->f_0 + (offset * 2), offset3);
    offset3 = object->f_4;
  }
  else
  {
    gen_callee_501581_00386b38(object, offset3, offset - offset2, frame.f_20);
    offset3 = object->f_4;
  }
  gen_callee_4cf300_00375bac(GT_LOAD_P(void, object->f_0_ptr), value2, (offset3 - object->f_0) & 0xfffffffe);
  return;
}
