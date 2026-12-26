/* GT PSP EBOOT 0x002b69ac - forward holder slot 0x30 with byte */
#include "r5u_b3.h"

void r5u_b3_002b69ac(void *unused, R5uB3Arg_002b6964 *arg, u32 value, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  R5uB3Holder_002b6964 *holder;
  (void) unused;
  holder = GT_LOAD_P(R5uB3Holder_002b6964, arg->f_8);
  if (holder == 0)
  {
    return;
  }
  GT_LOAD_FN(GtFn_R5uB3Vt_002b6964_f_30, GT_LOAD_P(R5uB3Vt_002b6964, GT_LOAD_P(R5uB3Obj_002b6964, holder->f_0)->f_0)->f_30)(GT_LOAD_P(R5uB3Obj_002b6964, holder->f_0), holder, value & 0xff, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
}
