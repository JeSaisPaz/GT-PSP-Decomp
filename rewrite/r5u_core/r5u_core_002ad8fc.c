/* GT PSP EBOOT 0x002ad8fc - leaf helper */
#include "r5u_core.h"

void r5u_core_002ad8fc(R5uObj_002ad8fc_value *value, R5uObj_002ad8fc_object2 *object2)
{
  u8 result;
  R5uObj_002ad8fc_ptr *entry;
  entry = GT_LOAD_P(R5uObj_002ad8fc_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afaf0);
  }
  result = GT_LOAD_FN(R5uVfn_002ad8fc_1, GT_LOAD_P(R5uVt_002ad8fc_ptr, entry->f_0)->f_44)(entry);
  value->f_14 = result;
  return;
}
