/* GT PSP EBOOT 0x002b530c - prepare an object allocation and invoke the context callback */
#include "r5u_b7.h"

void r5u_b7_002b530c(R5uB7Ctx_002b530c *ctx, R5uB7Arg_002b530c *arg, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  R5uB7Result_002b530c *result;
  R5uB7Alloc_002b530c *alloc;
  R5uB7Cb_002b530c callback;

  if (arg != 0)
  {
    if (arg->f_a8 == 0)
    {
      result = GT_LOAD_FN(GtFn_R5uB7InnerVt_002b530c_f_8, GT_LOAD_P(R5uB7InnerVt_002b530c, GT_LOAD_P(R5uB7Inner_002b530c, arg->f_54)->f_0)->f_8)(GT_LOAD_P(R5uB7Inner_002b530c, arg->f_54), arg, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      alloc = GT_LOAD_P(R5uB7Alloc_002b530c, ctx->f_10);
      result->f_30 = 0;
      result->f_28 = alloc->f_8;
      result->f_2c = alloc->f_c;
      r5u_callee_002b5168(alloc, (arg->f_b8 + 0xfu) & 0xfffffff0u);
    }
  }
  callback = GT_LOAD_FN(R5uB7Cb_002b530c, ctx->f_14);
  if (callback != 0)
  {
    callback(ctx->f_18, arg);
  }
}
