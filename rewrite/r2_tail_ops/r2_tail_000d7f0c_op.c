/* GT PSP EBOOT 0x000d7f0c - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_tail_000d7f0c_op(GenObj_t15_arg0_5ab7cb *arg)
{
  GenObj_t15_000d7f0c_tmp *item;
  u64 status;
  s64 index;
  if (arg->f_5bf != '\0')
  {
    switch (arg->f_5c4)
    {
      case 0:
        arg->f_5bf = 0;
        GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130)->f_18_u8 = 0;
        item = GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130);
        item->f_28_u32 = 0;
        item->f_2c = 0;
        GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130)->f_13_u8 = 0;
        r2_fn_000e0380(GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_640));
        return;

      case 1:
        if ((GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130)->f_19 != '\0') && ((item = r2_fn_000e08a4(GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_640)), (item == 0) || ((index = r2_fn_000e08e8(GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_640)), (index != 0) && ((status = r2_fn_000d5c70(arg), (index + 1000U) < status)))))))
      {
        arg->f_5c4 = 2;
      }
        break;

      case 2:
        r2_fn_000d3158(arg, 0);
        arg->f_5c4 = 3;
        break;

      case 3:
        item = r2_fn_b_000d60bc(arg);
        if ((item == 0) && ((item = r2_fn_000d63ec(arg), item != 0)))
      {
        r2_fn_000d74a8(arg, 3);
        item = GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130);
        if (item->f_1a == '\x03')
        {
          index = r2_fn_000d5c70(arg);
          item->f_28 = index + 0x5dc;
          arg->f_5c4 = 4;
        }
      }
        break;

      case 4:
        GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130)->f_18_u8 = 1;
        item = r2_fn_000d38ec(arg, 0, 0);
        if (item != 0)
      {
        arg->f_5c4 = 5;
      }
        break;

      case 5:
        item = r2_fn_b_000d60bc(arg);
        if (((item != 0) && ((item = r2_fn_000d63ec(arg), item != 0))) && ((r2_fn_000d74a8(arg, 1), GT_LOAD_P(GenObj_t15_000d7f0c_tmp, arg->f_130)->f_1a != '\x03')))
      {
        arg->f_5c4 = 0;
      }

    }

  }
  return;
}
