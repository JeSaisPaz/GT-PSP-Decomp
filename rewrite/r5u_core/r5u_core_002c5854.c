/* GT PSP EBOOT 0x002c5854 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c5854(R5uObj_002c5854_object *object, R5uObj_002c5854_value2 *value2)
{
  R5uObj_002c5854_tmp *entry;
  entry = GT_LOAD_P(R5uObj_002c5854_tmp, value2->f_4);
  if (entry->f_34 == '\0')
  {
    GT_LOAD_FN(R5uVfn_002c5854_1, GT_LOAD_P(R5uVt_002c5854_object, object->f_0)->f_78)(object, value2, 1);
  }
  r5u_callee_003304e0(r5u_arru8_004fc150);
  r5u_callee_002d169c(entry);
  r5u_callee2_00327800(r5u_arru8_004fc178, entry);
  return r5u_callee_0033057c(r5u_arru8_004fc150);
}
