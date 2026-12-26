/* GT PSP EBOOT 0x000ed110 - float query through nested virtual call */
#include "r2_rem_ops.h"

float r2_rem_000ed110_op(u32 unused, GenSelf_000ed110 *self, u32 value, u32 value2, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObjB_000ed110 *object = GT_LOAD_P(GenObjB_000ed110, self->f_8);
  GenObjC_000ed110 *entry;

  (void)unused;
  entry = GT_LOAD_FN(GenVfn_000ed110_1, GT_LOAD_P(GenVt_000ed110, object->f_0)->f_20)(object, value, gt_ptr_from_u32(value), gt_ptr_from_u32(value2), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  if (entry == 0)
    return 0.0f;
  return GT_LOAD_FN(GenVfnC_000ed110_1, GT_LOAD_P(GenVtC_000ed110, entry->f_0)->f_20)(entry, value2);
}
