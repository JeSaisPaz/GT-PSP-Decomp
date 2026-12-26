/* GT PSP EBOOT 0x000d3b04 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3b04_op(GenObj_t17_arg0_4ef0cf *arg, s32 arg_b, u32 arg_c, u32 arg_d_word)
{
  u8 arg_d = (u8) arg_d_word;
  GenObj_t17_000d3b04_tmp *item;
  GenObj_t17_000d3b04_tmp2 *item_b;
  s32 status;
  void *ref;
  u32 cnt;
  u32 ret_val;
  if (arg_b < 0)
  {
    ret_val = 0;
  }
  else
  {
    cnt = r2_fn_b_000d5f80(arg);
    if (((s32) (__INTPTR_TYPE__) arg_b) < ((s32) (__INTPTR_TYPE__) cnt))
    {
      item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + (arg_b * 0x2f8);
      if (item->f_1c == 0)
      {
        item_b = r2_fn_000d64c8(arg, 1);
        if (item_b == 0)
        {
          return 0;
        }
        cnt = r2_fn_b_000d5f80(arg);
        status = r2_fn_000d6a8c(arg);
        if (((s32) (__INTPTR_TYPE__) status) < ((s32) (__INTPTR_TYPE__) cnt))
        {
          item_b = (((void *)( arg))) + (arg_b * 8);
          status = item_b->f_5c;
          if (status < 1)
          {
            if (status != 0)
            {
              return 0;
            }
            if (item_b->f_58 == 0)
            {
              return 0;
            }
          }
        }
        else
        {
          r2_fn_b_000e3ebc(item, arg_b);
        }
        ref = r2_fn_000c7fd4();
        r2_fn_000c73a4(ref);
      }
      else
      {
        cnt = r2_fn_b_000d5f80(arg);
        status = r2_fn_000d6a8c(arg);
        if (((s32) (__INTPTR_TYPE__) cnt) <= ((s32) (__INTPTR_TYPE__) status))
        {
          r2_fn_a_003304e0((((void *)( arg))) + 0xc8);
          r2_fn_b_000e3ebc(item, arg_b);
          r2_fn_b_0033057c((((void *)( arg))) + 0xc8);
        }
      }
      r2_fn_000e44b0(item, 0);
      ret_val = 0;
      if (item->f_4 != 1)
      {
        r2_fn_000da24c(arg, 1, 0);
        item_b = r2_fn_a_000e4a84(item, arg_c);
        ret_val = 0;
        if (item_b != 0)
        {
          cnt = r2_fn_b_000d5f80(arg);
          status = r2_fn_000d6a8c(arg);
          if (((s32) (__INTPTR_TYPE__) status) < ((s32) (__INTPTR_TYPE__) cnt))
          {
            r2_fn_000e49a4(item);
            ref = ((void *)( GT_LOAD_P(void, arg->f_618_ptr)));
          }
          else
          {
            ref = ((void *)( GT_LOAD_P(void, arg->f_618_ptr)));
          }
          r2_fn_a_000cdfbc(ref, arg_b, arg_d);
          ret_val = 1;
        }
        r2_fn_a_000d5bbc(arg, 0, 0);
      }
    }
    else
    {
      ret_val = 0;
    }
  }
  return ret_val;
}
