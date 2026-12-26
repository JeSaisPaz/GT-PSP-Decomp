/* GT PSP EBOOT 0x000b90c4 - adapted operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"

void r2_tail_000b90c4_op(float arg, GenObj_t15_arg1_613451 *arg_b)
{
  s8 status;
  u8 index;
  s32 status_b;
  GenObj_t15_000b90c4_tmp2 *item;
  float fvalue;
  float fvalue2;
  item = GT_LOAD_P(GenObj_t15_000b90c4_tmp2, arg_b->f_24);
  if (item->f_a5 != '\x06')
  {
    r2_fn_000b8a5c(arg_b);
    r2_fn_000b8000(arg, arg_b);
    item->f_28 = GenBitsF32(((u32)( 0)));
  }
  status_b = r2_fn_000b89a8((((void *)( arg_b))) + 4);
  if (status_b == 0)
  {
    status = item->f_a5;
  }
  else
  {
    if (item->f_6f == '\0')
    {
      item->f_2c = GenBitsF32(((u32)( 0)));
      item->f_2 = item->f_2 | 8;
      return;
    }
    status = item->f_a5;
  }
  if (status == '\x06')
  {
    fvalue2 = 0.8f;
    fvalue = 0.0f;
    if (item->f_52 != '\0')
    {
      fvalue = (float) r2_fn_000b8b80(GenSubF(GT_LOAD_P(GenObj_t15_GenObjNest_000b90c4_1, arg_b->f_8)->f_6c4, 0.2777778f), (((void *)( arg_b))) + 4, 0);
      index = item->f_52_u8;
      fvalue2 = 0.0f;
      if (index < 0x1e)
      {
        fvalue = GenMulF(fvalue, GenMulF((float) index, 0.033366665f));
        fvalue2 = GenMulF(GenSubF(1.0f, GenMulF((float) index, 0.033366665f)), 0.8f);
      }
      item->f_52_u8 = index - 1;
    }
    if (fvalue < item->f_28)
    {
      item->f_28 = fvalue;
    }
    if (item->f_2c < fvalue2)
    {
      item->f_2c = fvalue2;
    }
  }
  else
  {
    item->f_2c = GenBitsF32(((u32)( 0x3f000000)));
  }
  return;
}
