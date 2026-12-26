/* GT PSP EBOOT 0x000d81f0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000d81f0_op(GenObj_rem_arg0_1fc8c3 *value)
{
  s32 state;
  u32 result;
  u32 result2;
  result = 1;
  if (value->f_640 == 0)
  {
    value->f_5bc = 1;
    value->f_5b0 = 0;
    gen_callee_73a72d_000e012c(1);
    gen_callee_a875ed_003304e0(((void *) value) + 0xc8);
    value->f_640_u32 = value->f_63c;
    gen_callee_bdf83c_0033057c(((void *) value) + 0xc8);
    gen_callee_bb332f_000e0160();
    result = 0;
    if (value->f_640 != 0)
    {
      state = gen_callee_737011_000e18dc(GT_LOAD_P(void, value->f_640_ptr));
      if (state == 0)
      {
        result2 = value->f_640_u32;
        result = GT_LOAD_FN(GenVfn_000d81f0_1, GT_LOAD_P(GenVt_000d81f0_obj1, ((GenObj_rem_000d81f0_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_70)(((GenObj_rem_000d81f0_obj1 *) GT_LOAD_P(void, value->f_148)));
        gen_callee_6a8e89_000e09d0(result2, result);
        result = 0;
        value->f_640_u32 = 0;
      }
      else
      {
        gen_callee_393961_fix75e67d_000e0b08(GT_LOAD_P(void, value->f_640_ptr), gen_code_000da6f8, gen_func_000d7990, gen_func_000dd5bc, value, value->f_124);
        gen_callee_7b8690_000e0b34(GT_LOAD_P(void, value->f_640_ptr), gen_code_000d8128, value);
        result2 = value->f_640_u32;
        result = GT_LOAD_FN(GenVfn_000d81f0_1, GT_LOAD_P(GenVt_000d81f0_obj1, ((GenObj_rem_000d81f0_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_70)(((GenObj_rem_000d81f0_obj1 *) GT_LOAD_P(void, value->f_148)));
        gen_callee_cefaf9_000e09c8(result2, result);
        gen_callee_51d34e_000e1148(GT_LOAD_P(void, value->f_640_ptr), 0, 0);
        gen_callee_a03cbe_fixae6e98_000e0718(GT_LOAD_P(void, value->f_640_ptr), gen_func_000d8bd4, value);
        result = 1;
      }
    }
  }
  return result;
}
