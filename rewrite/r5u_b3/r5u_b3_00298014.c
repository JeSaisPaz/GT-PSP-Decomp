/* GT PSP EBOOT 0x00298014 - locked nested table lookup slot 0x0c */
#include "r5u_b3.h"

void *r5u_b3_00298014(void *dst, R5uB3Base_00298014 *base, u32 index)
{
  R5uB3Obj_00298014 *item;
  r5u_callee_003304e0(base->f_4c);
  item = GT_LOAD_P(R5uB3Obj_00298014, GT_LOAD_P(R5uB3Inner_00298014, base->f_74)->f_14[index]);
  if (item == 0)
  {
    r5u_callee_00257b7c(r5u_str_004ae568);
  }
  GT_LOAD_FN(GtFn_R5uB3Vt_00298014_f_c, GT_LOAD_P(R5uB3Vt_00298014, item->f_0)->f_c)(dst, item);
  r5u_callee_0033057c(base->f_4c);
  return dst;
}
