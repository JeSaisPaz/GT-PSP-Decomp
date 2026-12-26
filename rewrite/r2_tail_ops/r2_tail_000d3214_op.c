/* GT PSP EBOOT 0x000d3214 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d3214_op(GenObj_t17_arg0_5994b1 *arg, u32 arg_b_word)
{
  u8 arg_b = (u8) arg_b_word;
  u8 slot;
  s32 index;
  GenObj_t17_000d3214_tmp2 *item;
  s32 index_b;
  s32 index_c;
  s32 status;
  r2_fn_000d87c0(arg, 0);
  index = arg->f_640;
  arg->f_5bc = 0;
  while (index != 0)
  {
    r2_fn_0032a2b8(1000);
    index = arg->f_640;
  }

  if (arg->f_5b5 != '\0')
  {
    index = r2_fn_a_000d6a84(arg);
    if (index != 0)
    {
      if (arg_b == '\0')
      {
        index = r2_fn_000d2fd4(arg, 0, 0, 0xffffffff);
        if (index == 0)
        {
          return 0;
        }
      }
      else
      {
        while (index = r2_fn_000d2fd4(arg, 0, 0, 0xffffffff), (index == 0) && ((index = r2_fn_00316844(), index == 0)))
        {
          r2_fn_0032a2b8(2000);
        }

        while (index = r2_fn_a_000d6a84(arg), (index != 0) && ((index = r2_fn_00316844(), index == 0)))
        {
          r2_fn_0032a2b8(2000);
        }

      }
    }
    index = r2_fn_a_000d5e58(arg);
    if (index != 0)
    {
      r2_fn_000d2e9c(arg);
    }
    index = r2_fn_000d6168(arg);
    if (0 < index)
    {
      do
      {
        r2_fn_0032a2b8(1000);
        slot = 1;
        index_c = 0;
        index = 0;
        while (1)
        {
          index_b = index;
          status = r2_fn_b_000d5f80(arg);
          index = index_b + 1;
          if (status <= index_b)
            break;
          item = (((void *)( GT_LOAD_P(void, arg->f_c0_ptr)))) + index_c;
          index_c = index_c + 0x2f8;
          if ((item->f_4 != 3) && ((status = r2_fn_a_000da8d4(arg, index_b), status == 0)))
          {
            slot = 0;
          }
        }

      }
      while (!slot);
      if (arg_b == '\0')
      {
        return 0;
      }
      index = 0;
      while (index_c = r2_fn_000d6168(arg), 0 < index_c)
      {
        index = index + 1;
        index_c = 0;
        if (index == ((index / 500) * 500))
        {
          while (1)
          {
            status = r2_fn_b_000d5f80(arg);
            if (status <= index_c)
              break;
            r2_fn_a_000da8d4(arg, index_c);
            index_c = index_c + 1;
          }

        }
        index_c = r2_fn_00316844();
        if (index_c != 0)
        {
          arg->f_11c = 0;
          arg->f_134 = 0;
          r2_fn_0032a2b8(16000);
          break;
        }
        r2_fn_0032a2b8(2000);
      }

    }
    r2_fn_000cde78(arg->f_618);
    if (arg->f_628 != 0)
    {
      arg->f_628_u32 = 0;
    }
    if (arg->f_630 != 0)
    {
      arg->f_630_u32 = 0;
    }
    r2_fn_000dcc50(arg);
    r2_fn_003003d8(GT_LOAD_P(void, arg->f_5d0_ptr));
    r2_fn_000d1afc((((void *)( arg))) + 4);
    r2_fn_000d1afc((((void *)( arg))) + 0xc);
    r2_fn_000d0d24((((void *)( arg))) + 4);
    arg->f_5b5 = 0;
    arg->f_80 = 0;
    arg->f_84 = 0;
    arg->f_59c = 0;
    arg->f_5c0 = 0;
  }
  return 1;
}
