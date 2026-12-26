/* GT PSP EBOOT 0x000b8000 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000b8000_op(float fvalue, GenObj_t14_arg1_bcf820 *arg_b)
{
  GenObj_t14_000b8000_tmp *item;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  item = GT_LOAD_P(GenObj_t14_000b8000_tmp, arg_b->f_24);
  fvalue5 = item->f_24;
  fvalue2 = GT_LOAD_P(GenObj_t14_GenObjNest_000b8000_1, arg_b->f_8)->f_4f4;
  fvalue3 = GT_LOAD_P(GenObj_t14_GenObjNest_000b8000_2, arg_b->f_18)->f_34;
  item->f_34 = fvalue;
  fvalue6 = GenMulF(fvalue2, fvalue3);
  if (fvalue5 < fvalue)
  {
    fvalue3 = GenAddF(fvalue6, fvalue5);
    item->f_24 = fvalue3;
    if (fvalue3 <= fvalue)
      goto label_1;
  }
  else
  {
    fvalue3 = fvalue5;
    if (fvalue5 <= fvalue)
      goto label_1;
    fvalue3 = GenSubF(fvalue5, fvalue6);
    item->f_24 = fvalue3;
    if (fvalue <= fvalue3)
      goto label_1;
  }
  item->f_24 = fvalue;
  fvalue3 = fvalue;
  label_1:
  fvalue3 = GenSubF(fvalue3, fvalue5);

  fvalue7 = GenSubF(fvalue3, item->f_4);
  fvalue4 = GenMulF(GenMulF(fvalue7, fvalue7), 0.001f);
  if (0.0f < fvalue7)
  {
    fvalue3 = GenSubF(fvalue3, fvalue4);
  }
  else
  {
    fvalue3 = GenAddF(fvalue3, fvalue4);
  }
  item->f_4 = fvalue3;
  item->f_24 = GenAddF(fvalue3, fvalue5);
  return;
}
