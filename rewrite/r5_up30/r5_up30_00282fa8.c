/* GT PSP EBOOT 0x00282fa8 - leaf helper */
#include "r5_up30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up30_00282fa8(GenObj_up30_arg0_a31912 *object, u32 value2)
{
  GenFrame_00282fa8 frame;
  gen_callee_d357c2_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004baf70);
  frame.f_20[0] = value2;
  gen_callee_687ace_00282d00(((void *) object) + 0x14, frame.f_20);
  return;
}
