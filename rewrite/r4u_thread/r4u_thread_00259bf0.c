/* GT PSP EBOOT 0x00259bf0 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00259bf0(R4uObj_00259bf0_value *value, R4uObj_00259bf0_object2 *object2)
{
  R4uObj_00259bf0_ptr *entry;
  u64 result;
  entry = GT_LOAD_P(R4uObj_00259bf0_ptr, object2->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac080);
  }
  result = GT_LOAD_FN(R4uVfn_00259bf0_1, GT_LOAD_P(R4uVt_00259bf0_ptr, entry->f_0)->f_50)(entry);
  value->f_18 = result;
  return;
}
