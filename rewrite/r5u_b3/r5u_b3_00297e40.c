/* GT PSP EBOOT 0x00297e40 - locked nested table lookup slot 0x0c */
#include "r5u_b3.h"

void *r5u_b3_00297e40(void *dst, R5uB3Base_00297e40 *base, u32 index)
{
  R5uB3Obj_00297e40 *item;
  r5u_callee_003304e0(base->f_4c);
  item = GT_LOAD_P(R5uB3Obj_00297e40, GT_LOAD_P(R5uB3Inner_00297e40, base->f_78)->f_14[index]);
  if (item == 0)
  {
    r5u_callee_00257b7c(r5u_str_004ae568);
  }
  GT_LOAD_FN(GtFn_R5uB3Vt_00297e40_f_c, GT_LOAD_P(R5uB3Vt_00297e40, item->f_0)->f_c)(dst, item);
  r5u_callee_0033057c(base->f_4c);
  return dst;
}
