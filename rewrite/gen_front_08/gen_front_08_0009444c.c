/* GT PSP EBOOT 0x0009444c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009444c(GenObj_front_08_arg0_9d88cf *object, u32 value2, u32 value3)
{
  GenObj_front_08_0009444c_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_38_ptr);
  GT_STORE_P(object->f_0 , gen_tbl_004be0a8);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0009444c_1, GT_LOAD_P(GenVt_0009444c_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  entry = (void *) GT_LOAD_P(void, object->f_30_ptr);
  object->f_38 = 0;
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0009444c_1, GT_LOAD_P(GenVt_0009444c_ptr, entry->f_0)->f_4)(entry, 0, 0);
  }
  object->f_30 = 0;
  gen_callee_8c04e9_000f497c(object);
  gen_callee_b738e8_00360654(object);
  return;
}
