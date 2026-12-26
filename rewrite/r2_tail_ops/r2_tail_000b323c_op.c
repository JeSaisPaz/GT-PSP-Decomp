/* GT PSP EBOOT 0x000b323c - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"
extern u8 gen_code_000b1d38[];

GenObj_tailfin_000b323c_tmp7 *r2_tail_000b323c_op(float arg_float, GenObj_tailfin_arg1_122478 *arg_b)
{
  u32 arg = gt_fpu_bits(arg_float);
  GenFrame_000b323c frame;
  u8 slot;
  s32 delay_cnt;
  void *outcome;
  GT_PTR32(void) *ref;
  u32 mid;
  u8 *cursor3;
  void *outcome_b;
  u32 count;
  u32 nbytes;
  u32 n;
  u32 idx;
  void *cmp_res;
  GenObj_tailfin_000b323c_tmp7 *item;
  if (((u32) arg_b->f_188) < 3u)
  {
    item = (GenObj_tailfin_000b323c_tmp7 *) (void *) (((u8 *) arg_b) + 0xa4 + (arg_b->f_188 * 0x48));
    item->f_44 = arg;
    cursor3 = (u8 *) (&arg_b->f_17c);
    GT_STORE_P(*((GT_PTR32(void) *) (void *) (cursor3 + (arg_b->f_188 * 4))), (void *) item);
    count = arg_b->f_188 + 1u;
    arg_b->f_188 = count;
    if ((count == 3u) && ((nbytes = (u32) (((u8 *) (&arg_b->f_188)) - cursor3), n = nbytes >> 2, 7u < nbytes)))
    {
      mid = (n - 2u) / 2u;
      ref = (GT_PTR32(void) *) (void *) (cursor3 + (mid * 4u));
      idx = 0;
      while (1)
      {
        r2_fn_p_003ada00(cursor3, mid - idx, n, GT_LOAD_P(void, *ref), gt_u32_from_ptr(gen_code_000b1d38));
        ref = (GT_PTR32(void) *) (void *) (((u8 *) ref) - 4);
        if (mid == idx)
          break;
        idx = idx + 1u;
      }
    }
  }
  else
  {
    delay_cnt = 6;
    do
    {
      slot = delay_cnt != (-1);
      delay_cnt = delay_cnt - 1;
    }
    while (slot);
    outcome_b = GT_LOAD_P(void, arg_b->f_17c_ptr);
    frame.f_40 = 0;
    cursor3 = (u8 *) (&arg_b->f_17c);
    frame.f_3c = arg;
    cmp_res = r2_fn_p_000b1d38(frame.f_80, outcome_b);
    item = 0;
    if (cmp_res != 0)
    {
      outcome = GT_LOAD_P(void, arg_b->f_184_ptr);
      GT_STORE_P(arg_b->f_184_ptr , outcome_b);
      r2_fn_p_003ada00(cursor3, 0, ((u32) (((s32) (((u8 *) (&arg_b->f_184)) - cursor3)) >> 2)), outcome, gt_u32_from_ptr(gen_code_000b1d38));
      item = (GenObj_tailfin_000b323c_tmp7 *) GT_LOAD_P(void, arg_b->f_184_ptr);
      item->f_44 = arg;
      r2_fn_p_003ad91c(cursor3, (((u32) (((s32) (((u8 *) (&arg_b->f_188)) - cursor3)) >> 2))) - 1u, 0, GT_LOAD_P(void, arg_b->f_184_ptr), gt_u32_from_ptr(gen_code_000b1d38));
    }
  }
  return item;
}
