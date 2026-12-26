/* GT PSP EBOOT 0x0005a31c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005a31c(GenObj_front_04_arg0_63b0e9 *object)
{
  GenObj_front_04_0005a31c_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0005a31c_1, GT_LOAD_P(GenVt_0005a31c_ptr, entry->f_0)->f_0)(entry, object->f_0);
    object->f_0 = 0;
    object->f_4 = 0;
  }
  return;
}
