/* GT PSP EBOOT 0x000bc66c - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000bc66c_op(GenObj_t12_arg0_5deb4e *arg)
{
  GenFrame_000bc66c frame;
  s8 status;
  GenObj_t12_000bc66c_tmp *item;
  u32 slot;
  item = ((void *)( GT_LOAD_P(void, arg->f_24_ptr)));
  slot = item->f_28;
  r2_fn_a_000b8a5c(arg);
  if (item->f_8 < 1)
  {
    if (GT_LOAD_P(GenObj_t12_GenObjNest_000bc66c_1, arg->f_8)->f_3 == '\x02')
    {
      item->f_28 = slot;
      item->f_24 = 0;
      item->f_34 = 0;
      r2_fn_000b8c9c(arg);
    }
    status = item->f_a5;
  }
  else
  {
    status = item->f_a5;
  }
  if ((status == '\a') || (status == '\t'))
  {
    r2_fn_000b90c4(arg, 0.0f);
  }
  else
  {
    r2_fn_000bac3c(arg);
    GT_LOAD_P(GenObj_t12_GenObjNest_000bc66c_2, arg->f_2c)->f_0 = GT_LOAD_P(GenObj_t12_GenObjNest_000bc66c_2, arg->f_2c)->f_0 & 0xfffffffe;
    r2_fn_000bbe70(arg, frame.f_40);
  }
  return;
}
