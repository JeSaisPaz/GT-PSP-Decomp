/* GT PSP EBOOT 0x00272e94 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00272e94(GenObj_26_b_arg0_a6ba5b *object, u32 value2, u32 value3, u32 value4)
{
  GenObj_26_b_00272e94_ptr *entry;
  entry = (GenObj_26_b_00272e94_ptr *) GT_LOAD_FN(GenVfn_00272e94_1, GT_LOAD_P(GenVt_00272e94_object, object->f_0)->f_24)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
  return GT_LOAD_FN(GenVfn_00272e94_2, GT_LOAD_P(GenVt_00272e94_ptr, entry->f_0)->f_11c)(entry, value2, value3, value4);
}
