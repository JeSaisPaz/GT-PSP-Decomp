/* GT PSP EBOOT 0x000b821c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b821c_op(GenObj_t15_arg0_4c95cb *arg)
{
  s8 index;
  GenObj_t15_000b821c_tmp *item;
  u8 index_b;
  GenObj_t15_000b821c_ptr *item_b;
  float fvalue;
  float fvalue2;
  item = GT_LOAD_P(GenObj_t15_000b821c_tmp, arg->f_24);
  item_b = GT_LOAD_P(GenObj_t15_000b821c_ptr, arg->f_2c);
  if (item->f_f == '\0')
  {
    if (item->f_6d == '\0')
    {
      if (item->f_6e < 0x3c)
      {
        if ((item_b->f_0 & 1) == 0)
        {
          index = item->f_a3;
          label_1:
          if (index == '\0')
            goto label_2;

          index_b = index - 1;
          item->f_a3_u8 = index_b;
        }
        else
        {
          fvalue2 = GenAddF((float) item_b->f_1c, GT_LOAD_P(GenObj_t15_GenObjNest_000b821c_1, arg->f_8)->f_14);
          fvalue = GenSubF((float) item_b->f_14, GT_LOAD_P(GenObj_t15_GenObjNest_000b821c_1, arg->f_8)->f_10);
          if (GenAddF(GenMulF(fvalue, fvalue), GenMulF(fvalue2, fvalue2)) < 10000.0f)
          {
            index = item->f_a3;
            goto label_1;
          }
          index_b = item->f_a3_u8;
          if (index_b < 0xb4)
          {
            index_b = index_b + 1;
            item->f_a3_u8 = index_b;
          }
        }
        if (index_b != 0)
        {
          return;
        }
      }
      else
      {
        item->f_a3_u8 = 0;
      }
    }
    else
    {
      item->f_a3_u8 = 0;
    }
  }
  else
  {
    item->f_a3_u8 = 0;
  }
  item = GT_LOAD_P(GenObj_t15_000b821c_tmp, arg->f_24);
  label_2:
  r2_fn_000b75a0(item);

  return;
}
