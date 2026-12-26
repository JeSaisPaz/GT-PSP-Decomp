/* GT PSP EBOOT 0x000e137c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e137c_op(GenObj_rem_arg0_26ddd7 *object, GenObj_rem_arg1_e017c9 *object2)
{
  void *handle;
  GenObj_rem_000e137c_tmp2 *entry;
  entry = GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0);
  if (entry->f_a4 == 0)
  {
    handle = (void *) GT_LOAD_FN(GenVfn_000e137c_4, GT_LOAD_P(GenVt_000e137c_object2, object2->f_0)->f_18)(object2, object2);
    GT_STORE_P(entry->f_a4_ptr2 , handle);
    GT_LOAD_FN(GenVfn_000e137c_1, GT_LOAD_P(GenVt_000e137c_obj1, ((GenObj_rem_000e137c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1))->f_0)->f_8)(GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1), 0x1010);
    GT_LOAD_FN(GenVfn_000e137c_2, GT_LOAD_P(GenVt_000e137c_obj1, ((GenObj_rem_000e137c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1))->f_0)->f_14)(GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1), object, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0)))) + 0xa4)))) + 0x0))));
    GT_LOAD_FN(GenVfn_000e137c_2, GT_LOAD_P(GenVt_000e137c_obj1, ((GenObj_rem_000e137c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1))->f_0)->f_18)(GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1), gen_code_003b46bc, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
    GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_50c = 0;
    GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_508 = 0;
    GT_LOAD_FN(GenVfn_000e137c_3, GT_LOAD_P(GenVt_000e137c_obj1, ((GenObj_rem_000e137c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e137c_tmp2, object->f_0)->f_a4_ptr1))->f_0)->f_28)(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0)))) + 0xa4))));
    return;
  }
  return;
}
