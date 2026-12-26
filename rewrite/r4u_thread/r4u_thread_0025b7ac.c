/* GT PSP EBOOT 0x0025b7ac - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025b7ac(R4uObj_0025b7ac_value *value, R4uObj_0025b7ac_object2 *object2)
{
  u32 result;
  R4uObj_0025b7ac_ptr *entry;
  entry = GT_LOAD_P(R4uObj_0025b7ac_ptr, object2->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac0f8);
  }
  result = GT_LOAD_FN(R4uVfn_0025b7ac_1, GT_LOAD_P(R4uVt_0025b7ac_ptr, entry->f_0)->f_4c)(entry);
  value->f_14 = result;
  return;
}
