/* GT PSP EBOOT 0x0006f260 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_0006f260(GenObj_sg2_c2_arg0_7ffac7 *value, u32 value2, s8 *object3)
{
  GenFrame_0006f260 frame;
  u32 result;
  GenObj_sg2_c2_0006f260_tmp2 *entry;
  u32 *handle;
  GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, value->f_5c)->f_100 = (GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, value->f_5c)->f_100 & 0xfffffff7) | ((value2 & 1) << 3);
  entry = GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, value->f_5c);
  entry->f_120 = 0;
  entry->f_12c = 0;
  entry->f_124 = 0;
  entry->f_128 = 0;
  if ((object3 == 0) || ((*object3) == '\0'))
  {
    GT_STORE_P(frame.f_2c[0] , (void *) gen_arru8_005712a4);
    gen_callee_2eff7a_003918a8(frame.f_2c, (GenObj_sg2_c2_GenObjNest_0006f260_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, value->f_5c)) + 0x10c));
    handle = (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, frame.f_2c[0])) + (-0xc));
    if ((handle != gen_arru32_00571298) && ((gt_xadd_0035c804((u8 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, frame.f_2c[0])) + (-4)), 0xffffffff) < 1)))
    {
      gen_callee_42d816_0038f554(handle, frame.f_30);
    }
  }
  else
  {
    entry = GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, value->f_5c);
    result = gen_callee_b6f245_00331f60(object3);
    gen_callee_5c778a_003905c4(((void *) entry) + 0x10c, object3, result);
  }
  if ((value2 & 0xff) != 0)
  {
    gen_callee_766e68_002f03d0(((void *) value) + 0xc, (GenObj_sg2_c2_GenObjNest_0006f260_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c2_0006f260_tmp2, value->f_5c)) + 0x120));
  }
  return;
}
