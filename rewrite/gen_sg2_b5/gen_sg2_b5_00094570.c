/* GT PSP EBOOT 0x00094570 - leaf helper */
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

void gen_sg2_b5_00094570(GenObj_sg2_b5_arg0_3d6a75 *value, u32 value2, u32 value3, void *value4)
{
  GenFrame_00094570 frame;
  s32 offset;
  u32 result;
  void *handle;
  void *handle2;
  (void) value3;
  offset = gen_callee_c438d9_000f4d58(value, value2);
  gen_callee_aefcd7_00093470(offset + 0x20, value4);
  if ((value->f_40 != 0) && (value4 != 0))
  {
    offset = gen_callee_9c2f7d_000937d4(value4);
    if (offset == 1)
    {
      result = gen_callee_c7f693_0009454c(value, value2);
      handle2 = (void *) GT_LOAD_P(void, value->f_40_ptr);
      handle = gen_callee_421906_000930e0(value4);
      gen_callee_810f9c_000944e4(handle2, value2, handle, result);
    }
    else
    {
      frame.f_30 = 0;
      frame.f_2c = 0;
      frame.f_28 = 0;
      GT_LOAD_FN(GenVfn_00094570_1, GT_LOAD_P(GenVt_00094570_obj1, ((GenObj_sg2_b5_00094570_obj1 *) GT_LOAD_P(void, value->f_40_ptr))->f_0)->f_14)(GT_LOAD_P(void, value->f_40_ptr), value2, &frame.f_30, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x40)))) + 0x0)))) + 0x14))));
    }
  }
  return;
}
