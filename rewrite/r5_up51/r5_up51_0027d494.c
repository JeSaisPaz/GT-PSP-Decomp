/* GT PSP EBOOT 0x0027d494 - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up51_0027d494(GenObj_up51_arg0_9f031a *object)
{
  GenFrame_0027d494 frame;
  gen_callee_d357c2_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b4798);
  GT_STORE_P(object->f_24 , &object->f_18);
  GT_STORE_P(object->f_20 , &object->f_18);
  object->f_28 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  GT_STORE_P(object->f_14_ptr1 , object);
  gen_callee_0dde08_0027d2d4(frame.f_20);
  gen_callee_0ea806_00272abc(((void *) object) + 0x2c, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return gen_callee_d4a319_00272aa0(((void *) object) + 0x30);
}
