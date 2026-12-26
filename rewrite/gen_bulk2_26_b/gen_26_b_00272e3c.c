/* GT PSP EBOOT 0x00272e3c - leaf helper */
#include "gen_bulk2_26_b.h"

void *gen_26_b_00272e3c(GenObj_26_b_arg0_a5fbb7 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  GenObj_26_b_00272e3c_ptr *entry;
  entry = (GenObj_26_b_00272e3c_ptr *) GT_LOAD_FN(GenVfn_00272e3c_1, GT_LOAD_P(GenVt_00272e3c_object, object->f_0)->f_24)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8);
  return GT_LOAD_FN(GenVfn_00272e3c_2, GT_LOAD_P(GenVt_00272e3c_ptr, entry->f_0)->f_10c)(entry, value2, value3);
}
