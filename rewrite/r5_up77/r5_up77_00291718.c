/* GT PSP EBOOT 0x00291718 - leaf helper */
#include "r5_up77.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up77_arg0_8c0040 *r5_up77_00291718(GenObj_up77_arg0_8c0040 *object, GenObj_up77_arg1_dc8d16 *value2)
{
  GenFrame_00291718 frame;
  u32 result;
  void *handle;
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  if (value2->f_1c != 0)
  {
    gen_callee_f94969_003fcad4(frame.f_1c, value2->f_14, value2->f_1c, frame.f_1f);
    handle = GT_LOAD_P(u8, frame.f_1c[0]);
    result = gen_callee_b6f245_00331f60(GT_LOAD_P(u8, frame.f_1c[0]));
    gen_callee_b95155_003864c0(object, handle, result);
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
    }
  }
  return object;
}
