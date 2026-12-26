/* GT PSP EBOOT 0x000e6d68 - leaf helper */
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

void r2_rem_000e6d68_op(GenObj_rem_arg0_403743 *value)
{
  GenFrame_000e6d68 frame;
  s32 state;
  if (value->f_588 == '\0')
  {
    gen_callee_4353ec_0033a73c(&frame.f_40);
    gen_callee_c4ffe4_0033a714(&frame.f_40);
    frame.f_40 = 0x40;
    frame.f_3c = 1000;
    frame.f_38 = 1;
    frame.f_37 = 1;
    gen_callee_6105b0_0033a778(&frame.f_40, gt_u32_from_ptr((const void *)gen_func_000e856c), gt_u32_from_ptr((const void *)gen_func_000e861c), value);
    state = GT_LOAD_FN(GenVfn_000e6d68_1, GT_LOAD_P(GenVt_000e6d68_obj1, ((GenObj_rem_000e6d68_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_64)(GT_LOAD_P(void, value->f_538), &frame.f_40);
    value->f_578 = state;
    if ((-1) < state)
    {
      gen_callee_c4ffe4_0033a714(&frame.f_40);
      frame.f_40 = 0x120;
      frame.f_3c = 1000;
      frame.f_38 = 1;
      frame.f_37 = 1;
      gen_callee_6105b0_0033a778(&frame.f_40, gt_u32_from_ptr((const void *)gen_func_000e7cbc), 0, value);
      state = GT_LOAD_FN(GenVfn_000e6d68_1, GT_LOAD_P(GenVt_000e6d68_obj1, ((GenObj_rem_000e6d68_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_64)(GT_LOAD_P(void, value->f_538), &frame.f_40);
      value->f_580 = state;
      if ((-1) < state)
      {
        gen_callee_c4ffe4_0033a714(&frame.f_40);
        frame.f_40 = 0x1c;
        frame.f_3c = 1000;
        frame.f_38 = 1;
        frame.f_37 = 1;
        gen_callee_6105b0_0033a778(&frame.f_40, gt_u32_from_ptr((const void *)gen_func_000e7cfc), 0, value);
        state = GT_LOAD_FN(GenVfn_000e6d68_1, GT_LOAD_P(GenVt_000e6d68_obj1, ((GenObj_rem_000e6d68_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_64)(GT_LOAD_P(void, value->f_538), &frame.f_40);
        value->f_57c = state;
        if ((-1) < state)
        {
          gen_callee_c4ffe4_0033a714(&frame.f_40);
          frame.f_3c = 500;
          frame.f_40 = 0x40;
          frame.f_38 = 1;
          frame.f_37 = 1;
          gen_callee_6105b0_0033a778(&frame.f_40, gt_u32_from_ptr((const void *)gen_func_000e8328), gt_u32_from_ptr((const void *)gen_func_000e83c4), value);
          state = GT_LOAD_FN(GenVfn_000e6d68_1, GT_LOAD_P(GenVt_000e6d68_obj1, ((GenObj_rem_000e6d68_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_64)(GT_LOAD_P(void, value->f_538), &frame.f_40);
          value->f_584 = state;
          if ((-1) < state)
          {
            gen_callee_c4ffe4_0033a714(&frame.f_40);
            frame.f_40 = gen_data_004e5c54;
            frame.f_3c = 1000;
            frame.f_38 = 1;
            frame.f_37 = 1;
            gen_callee_6105b0_0033a778(&frame.f_40, 0, 0, value);
            gen_data_004d93ac = GT_LOAD_FN(GenVfn_000e6d68_1, GT_LOAD_P(GenVt_000e6d68_obj1, ((GenObj_rem_000e6d68_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_64)(GT_LOAD_P(void, value->f_538), &frame.f_40);
            if ((-1) < ((s32) gen_data_004d93ac))
            {
              gen_callee_c4ffe4_0033a714(&frame.f_40);
              frame.f_40 = value->f_590;
              frame.f_3c = value->f_594;
              frame.f_38 = 0;
              frame.f_37 = 0;
              gen_callee_6105b0_0033a778(&frame.f_40, 0, 0, value);
              state = GT_LOAD_FN(GenVfn_000e6d68_1, GT_LOAD_P(GenVt_000e6d68_obj1, ((GenObj_rem_000e6d68_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_64)(GT_LOAD_P(void, value->f_538), &frame.f_40);
              value->f_58c = state;
              if ((-1) < state)
              {
                value->f_588 = 1;
              }
            }
          }
        }
      }
    }
  }
  return;
}
