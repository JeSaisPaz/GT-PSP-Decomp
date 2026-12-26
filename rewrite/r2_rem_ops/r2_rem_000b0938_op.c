/* GT PSP EBOOT 0x000b0938 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000b0938_op(GenObj_rem_arg0_12846f *value)
{
  void *handle;
  s32 state;
  handle = gen_callee_79c460_000b0384(value->f_14);
  GT_STORE_P(value->f_38_ptr1 , handle);
  value->f_1b8 = 0;
  value->f_1c0 = 0;
  value->f_1c4 = 0;
  value->f_1bc = 0;
  value->f_1c8 = 0;
  value->f_1d0 = 0;
  value->f_1d4 = 0;
  value->f_1cc = 0;
  value->f_1d8 = 0;
  value->f_1dc = 0;
  value->f_1e4 = 0;
  value->f_1e8 = 0;
  value->f_1e0 = 0;
  value->f_1f0 = 0;
  value->f_1f4 = 0;
  value->f_1ec = 0;
  value->f_1fc = 0;
  value->f_200 = 0;
  value->f_1f8 = 0;
  value->f_208 = 0;
  value->f_20c = 0;
  value->f_204 = 0;
  value->f_214 = 0;
  value->f_218 = 0;
  value->f_210 = 0;
  value->f_220 = 0;
  value->f_224 = 0;
  value->f_21c = 0;
  value->f_22c = 0xffff;
  value->f_228 = 0xffff;
  value->f_22a = 0xffff;
  state = GT_LOAD_FN(GenVfn_000b0938_1, GT_LOAD_P(GenVt_000b0938_obj1, ((GenObj_rem_000b0938_obj1 *) GT_LOAD_P(void, value->f_4))->f_0)->f_5c)(GT_LOAD_P(void, value->f_4), value->f_3fc, ((void *) value) + 0x1e0, gt_u32_from_ptr(((void *) value) + 0x1ec), gt_u32_from_ptr(((void *) value) + 0x1f8), gt_u32_from_ptr(((void *) value) + 0x204));
  if (state != 0)
  {
    gen_callee_f1f587_000b744c(((void *) value) + 0x3c, state, ((void *) value) + 8, value->f_18, value->f_3fc);
  }
  gen_callee_ffb19d_000b15ec(&value->f_1b8, ((void *) value) + 8);
  gen_callee_518c12_000b2664(((void *) value) + 0x260);
  gen_callee_30d60a_000b0894(value);
  return;
}
