/* GT PSP EBOOT 0x00438edc - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_t30_00438edc(GenObj_t30_arg0_b8ec2d *value)
{
  u32 result;
  GenObj_t30_00438edc_ptr *entry;
  entry = GT_LOAD_P(GenObj_t30_00438edc_ptr, value->f_14);
  if (entry == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_00438edc_1, GT_LOAD_P(GenVt_00438edc_ptr, entry->f_0)->f_8)(entry);
  return result;
}
