/* GT PSP EBOOT 0x0043b180 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r8u_sample_0043b180(GenObj_r8u_sample_arg0_8efb64 *object, u32 value2, u32 value3)
{
  (void) value2;
  GenObj_r8u_sample_0043b180_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004d3000);
  entry = (void *) GT_LOAD_P(void, object->f_8_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0043b180_1, GT_LOAD_P(GenVt_0043b180_ptr, entry->f_0)->f_0)(entry, object->f_4, gt_ptr_from_u32(value3));
    object->f_8 = 0;
    object->f_4 = 0;
  }
  return gen_callee_002ee0e8(object);
}
