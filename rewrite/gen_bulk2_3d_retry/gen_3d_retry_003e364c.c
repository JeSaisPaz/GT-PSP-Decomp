/* GT PSP EBOOT 0x003e364c - leaf helper */
#include "gen_bulk2_3d_retry.h"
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

u32 gen_3d_retry_003e364c(GenObj_3d_retry_arg0_64d7ac *object)
{
  GenFrame_003e364c frame;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004c7a90);
  gen_callee_3403e7_002579ec(((void *) object) + 0x3c);
  gen_callee_3403e7_002579ec(((void *) object) + 0x38);
  gen_callee_c445a4_003816b0(object->f_2c, object->f_30, frame.f_20);
  offset = object->f_2c;
  if (offset != 0)
  {
    gen_callee_8d52c2_00257c54(offset, ((object->f_34 - offset) >> 2) << 2, 4);
  }
  gen_callee_d88d91_00170124(object);
  return gen_callee_5f5d22_00257c54(object, 0x48, 4);
}
