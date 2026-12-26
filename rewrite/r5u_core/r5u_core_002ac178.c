/* GT PSP EBOOT 0x002ac178 - leaf helper */
#include "r5u_core.h"

void r5u_core_002ac178(R5uObj_002ac178_value *value, R5uObj_002ac178_object2 *object2)
{
  u16 result;
  R5uObj_002ac178_ptr *entry;
  entry = GT_LOAD_P(R5uObj_002ac178_ptr, object2->f_0);
  if (entry == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afa78);
  }
  result = GT_LOAD_FN(R5uVfn_002ac178_1, GT_LOAD_P(R5uVt_002ac178_ptr, entry->f_0)->f_48)(entry);
  value->f_14 = result;
  return;
}
