/* GT PSP EBOOT 0x000e1300 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e1300_op(GenObj_rem_arg0_458474 *object)
{
  s32 state;
  GenObj_rem_000e1300_ptr *entry;
  u32 word;
  entry = GT_LOAD_P(GenObj_rem_000e1300_ptr, object->f_0);
  word = 0;
  if ((entry->f_548 != (-1)) && (entry->f_548 == entry->f_54c))
  {
    state = GT_LOAD_FN(GenVfn_000e1300_2, GT_LOAD_P(GenVt_000e1300_ptr, entry->f_0)->f_38)(entry, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0)))) + 0x548))));
    word = 0;
    if (state != 0)
    {
      state = GT_LOAD_FN(GenVfn_000e1300_1, GT_LOAD_P(GenVt_000e1300_obj1, ((GenObj_rem_000e1300_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e1300_ptr, object->f_0)))->f_0)->f_34)(((GenObj_rem_000e1300_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e1300_ptr, object->f_0))));
      word = 1;
      if (state == 0)
      {
        word = 0;
      }
    }
  }
  return word;
}
