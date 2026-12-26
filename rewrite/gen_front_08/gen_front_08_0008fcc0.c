/* GT PSP EBOOT 0x0008fcc0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008fcc0(GenObj_front_08_arg0_63b0e9 *object)
{
  GenObj_front_08_0008fcc0_ptr *entry;
  gen_callee_10d306_0008fc78(object);
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0008fcc0_1, GT_LOAD_P(GenVt_0008fcc0_ptr, entry->f_0)->f_0)(entry, object->f_0);
    object->f_0 = 0;
    object->f_4 = 0;
  }
  return;
}
