/* GT PSP EBOOT 0x00094c10 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_00094c10(GenObj_sg2_b5_arg0_5703fe *value, u32 value2)
{
  GenFrame_00094c10 frame;
  void *handle;
  s32 offset;
  s32 state;
  u32 result;
  if (value->f_40 != 0)
  {
    handle = gen_callee_b4cd04_00094744(value->f_34, GT_LOAD_P(void, value->f_40_ptr), value2);
    frame.f_18 = 0xffffffff;
    frame.f_20 = 0;
    frame.f_1c = 0;
    GT_STORE_P(frame.f_14 , 0);
    frame.f_20 = gen_callee_2c1e45_00148f58(value->f_34, value2);
    frame.f_1c = gen_callee_247d5e_00148fb8(value->f_34, value2);
    frame.f_18 = value2;
    GT_STORE_P(frame.f_14 , handle);
    GT_LOAD_FN(GenVfn_00094c10_1, GT_LOAD_P(GenVt_00094c10_obj1, ((GenObj_sg2_b5_00094c10_obj1 *) GT_LOAD_P(void, value->f_40_ptr))->f_0)->f_10)(GT_LOAD_P(void, value->f_40_ptr), value2, &frame.f_20, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x40))));
  }
  offset = gen_callee_a5089e_000f4aa4(value, value2);
  if ((value->f_40 != 0) && (0 < offset))
  {
    offset = gen_callee_c438d9_000f4d58(value, value2);
    if ((offset != 0) && ((state = gen_callee_2ec87a_000937d4(offset + 0x20), state == 1)))
    {
      handle = gen_callee_ef98c1_000930e0(offset + 0x20);
      result = gen_callee_c7f693_0009454c(value, value2);
      gen_callee_1f1ae8_000944e4(GT_LOAD_P(void, value->f_40_ptr), value2, handle, result);
    }
  }
  return;
}
