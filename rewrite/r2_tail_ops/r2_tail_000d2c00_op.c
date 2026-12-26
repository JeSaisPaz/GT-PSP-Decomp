/* GT PSP EBOOT 0x000d2c00 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d2c00_op(GenObj_tailfin_arg0_c70704 *arg, s32 arg_b)
{
  GenObj_tailfin_000d2c00_tmp *item;
  void *ref;
  u64 outcome;
  u32 n_max;
  u32 n_cur;
  u32 idx;
  n_max = r2_fn_b_000d5f80(arg);
  n_cur = r2_fn_000d6a8c(arg);
  if (((s32) n_cur) < ((s32) n_max))
  {
    item = (((void *)( arg))) + (arg_b * 8);
    if (item->f_5c < 0)
    {
      item->f_58_u32 = 0;
      item->f_5c_u32 = 0;
      ref = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
    }
    else
    {
      ref = ((void *)( GT_LOAD_P(void, arg->f_640_ptr)));
    }
    if (ref != 0)
    {
      r2_fn_000e069c(ref, arg_b);
      return;
    }
    if ((item->f_5c < 1) && ((item->f_5c != 0) || (item->f_58 == 0)))
    {
      item->f_58_u32 = 0xffffffff;
      item->f_5c_u32 = 0xffffffff;
      for (idx = 0; n_cur = r2_fn_000d6a8c(arg), ((s32) idx) < ((s32) n_cur); idx = idx + 1)
      {
        if (*(((s8 *) GT_LOAD_P(void, arg->f_130_ptr)) + idx + 0x50) == (-1))
        {
          outcome = r2_fn_000d5c70(arg);
          ref = ((void *)( GT_LOAD_P(void, arg->f_c0_ptr)));
          *(((u64 *)( ((((void *)(((u8 *)((((void *)( arg))) + (arg_b * 8))) + (0x58)))))))) = outcome;
          r2_fn_b_000e3ebc((((void *)(((u8 *)(ref)) + ((arg_b * 0x2f8))))), idx);
          *(((s8 *) GT_LOAD_P(void, arg->f_130_ptr)) + idx + 0x50) = ((s8)( arg_b));
          return;
        }
      }

    }
  }
  return;
}
