/* GT PSP EBOOT 0x000e7d38 - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000e7d38_op(GenObj_rem_arg0_d23d09 *value)
{
  GenFrame_000e7d38 frame;
  u32 result;
  if (value->f_588 == '\0')
  {
    result = GT_LOAD_FN(GenVfn_000e7d38_1, GT_LOAD_P(GenVt_000e7d38_obj1, ((GenObj_rem_000e7d38_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_78)(GT_LOAD_P(void, value->f_538), gen_tbl_004d9564, value, 0, 0);
    value->f_578 = result;
    result = GT_LOAD_FN(GenVfn_000e7d38_1, GT_LOAD_P(GenVt_000e7d38_obj1, ((GenObj_rem_000e7d38_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_78)(GT_LOAD_P(void, value->f_538), gen_data_004d93e8, value, 0, 0);
    value->f_580 = result;
    result = GT_LOAD_FN(GenVfn_000e7d38_1, GT_LOAD_P(GenVt_000e7d38_obj1, ((GenObj_rem_000e7d38_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_7c)(GT_LOAD_P(void, value->f_538), gen_data_004d93cc, value, 0, 0);
    value->f_57c = result;
    result = GT_LOAD_FN(GenVfn_000e7d38_1, GT_LOAD_P(GenVt_000e7d38_obj1, ((GenObj_rem_000e7d38_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_7c)(GT_LOAD_P(void, value->f_538), gen_tbl_004d93b0, value, 0, 0);
    value->f_584 = result;
    if (gen_data_004e5c54 != 0)
    {
      GT_STORE_P(frame.f_30 , (void *) gen_str_0049cb24);
      frame.f_2c = gen_data_004e5c54;
      frame.f_28 = 1000;
      frame.f_24 = 6;
      frame.f_1f = 1;
      frame.f_20 = 1;
      frame.f_1c = 0;
      frame.f_18 = 0;
      gen_data_004d93ac = GT_LOAD_FN(GenVfn_000e7d38_1, GT_LOAD_P(GenVt_000e7d38_obj1, ((GenObj_rem_000e7d38_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_7c)(GT_LOAD_P(void, value->f_538), &frame.f_30, value, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x538))), 1);
    }
    frame.f_2c = value->f_590;
    if (frame.f_2c != 0)
    {
      frame.f_28 = value->f_594;
      GT_STORE_P(frame.f_30 , (void *) gen_str_0049cb34);
      frame.f_24 = 9;
      frame.f_20 = 0;
      frame.f_1f = 0;
      frame.f_1c = 0;
      frame.f_18 = 0;
      result = GT_LOAD_FN(GenVfn_000e7d38_1, GT_LOAD_P(GenVt_000e7d38_obj1, ((GenObj_rem_000e7d38_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_7c)(GT_LOAD_P(void, value->f_538), &frame.f_30, value, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x538))), 0);
      value->f_58c = result;
    }
  }
  value->f_588 = 1;
  return;
}
