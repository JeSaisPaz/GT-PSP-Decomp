/* GT PSP EBOOT 0x000d1cf0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d1cf0_op(GenObj_rem_arg0_63b0e9 *object)
{
  GenObj_rem_000d1cf0_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000d1cf0_1, GT_LOAD_P(GenVt_000d1cf0_ptr, entry->f_0)->f_0)(entry, object->f_0);
    object->f_0 = 0;
    object->f_4 = 0;
  }
  return;
}
