/* GT PSP EBOOT 0x000943dc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000943dc(GenObj_front_08_arg0_9d88cf *object, u32 value2, u32 value3, float fvalue4)
{
  GenObj_front_08_000943dc_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_38_ptr);
  GT_STORE_P(object->f_0 , gen_tbl_004be0a8);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000943dc_1, GT_LOAD_P(GenVt_000943dc_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
  }
  entry = (void *) GT_LOAD_P(void, object->f_30_ptr);
  object->f_38 = 0;
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000943dc_1, GT_LOAD_P(GenVt_000943dc_ptr, entry->f_0)->f_4)(entry, 0, 0, 0.0f);
  }
  object->f_30 = 0;
  gen_callee_8c04e9_000f497c(object);
  return;
}
