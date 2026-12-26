/* GT PSP EBOOT 0x000d2fd4 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000d2fd4_op(GenObj_t17_arg0_2c0ef4 *arg, u32 arg_b, u32 arg_c_word, u32 arg_d)
{
  u8 arg_c = (u8) arg_c_word;
  u8 status;
  GenObj_t17_000d2fd4_tmp *item;
  GenObj_t17_000d2fd4_tmp2 *item_b;
  u32 status_b;
  u32 status_c;
  u32 status_d;
  s64 index;
  s32 status_e;
  status_e = r2_fn_a_000d6a84(arg);
  if (status_e == 0)
  {
    item = ((void *)( GT_LOAD_P(GenObj_t17_000d2fd4_tmp2, arg->f_130)));
    if ((item->f_38 == 0) && (item->f_3c == 0))
    {
      return 0;
    }
    item->f_38_u32 = 0;
    item->f_3c_u32 = 0;
    item = ((void *)( GT_LOAD_P(GenObj_t17_000d2fd4_tmp2, arg->f_130)));
    item->f_40 = 0;
    item->f_44 = 0;
    r2_fn_000d81b8(arg, 2);
    arg->f_26 = arg_c;
    return 1;
  }
  index = r2_fn_000d5c70(arg);
  status_c = ((u32)( (index + (((u64)( arg_b))))));
  status_d = ((u32)( ((index + (((u64)( arg_b)))) >> 0x20)));
  status_e = r2_fn_000d6adc(arg);
  if (status_e == 0)
  {
    item = GT_LOAD_P(GenObj_t17_000d2fd4_tmp, arg->f_640);
  }
  else
  {
    status_b = GT_LOAD_P(GenObj_t17_000d2fd4_tmp2, arg->f_130)->f_44;
    if (status_d < status_b)
    {
      item = GT_LOAD_P(GenObj_t17_000d2fd4_tmp, arg->f_640);
    }
    else
    {
      if (status_b != status_d)
      {
        return 1;
      }
      if (GT_LOAD_P(GenObj_t17_000d2fd4_tmp2, arg->f_130)->f_40 <= status_c)
      {
        return 1;
      }
      item = GT_LOAD_P(GenObj_t17_000d2fd4_tmp, arg->f_640);
    }
  }
  if (item == 0)
  {
    item_b = GT_LOAD_P(GenObj_t17_000d2fd4_tmp2, arg->f_130);
    label_1:
    status = arg->f_5b9;

  }
  else
  {
    status_e = r2_fn_000e1b9c(item);
    item_b = GT_LOAD_P(GenObj_t17_000d2fd4_tmp2, arg->f_130);
    if (status_e == 0)
      goto label_1;
    if (((u8) item_b->f_13) == '\0')
    {
      arg->f_5b9 = arg_c ^ 1;
      goto label_1;
    }
    status = arg->f_5b9;
  }
  if (status == '\0')
  {
    item_b->f_40 = status_c;
  }
  else
  {
    if (((u8) item_b->f_13) == '\0')
    {
      item_b->f_40 = 0;
      item_b->f_44 = 0;
      goto label_2;
    }
    item_b->f_40 = status_c;
  }
  item_b->f_44 = status_d;
  label_2:
  arg->f_2c = arg_d;

  arg->f_26 = arg_c;
  return 1;
}
