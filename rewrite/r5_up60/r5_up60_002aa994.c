/* GT PSP EBOOT 0x002aa994 - leaf helper */
#include "r5_up60.h"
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

u32 r5_up60_002aa994(GenObj_up60_arg0_70c448 *object)
{
  GenFrame_002aa994 frame;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004d1618);
  gen_callee_4803e3_00426dcc(object->f_3c, object->f_40, frame.f_20);
  offset = object->f_3c;
  if (offset != 0)
  {
    gen_callee_8d52c2_00257c54(offset, ((object->f_44 - offset) >> 2) << 2, 4);
  }
  gen_callee_b14d39_00426e10(((void *) object) + 0x24, object->f_2c);
  gen_callee_1747b6_002aa904(object);
  return gen_callee_5f5d22_00257c54(object, 0x48, 4);
}
