/* GT PSP EBOOT 0x002bbfa0 - leaf helper */
#include "r5u_core.h"

void r5u_core_002bbfa0(float value_f, R5uObj_002bbfa0_value2 *value2, void (*object3)(float, u32))
{
  R5uObj_002bbfa0_ptr *entry;
  u32 result;
  void *handle;
  handle = ((void *) value2) + 0xc;
  r5u_callee_003304e0(handle);
  entry = GT_LOAD_P(R5uObj_002bbfa0_ptr, value2->f_4);
  while (entry != 0)
  {
    result = entry->f_0;
    entry = GT_LOAD_P(R5uObj_002bbfa0_ptr, entry->f_8);
    r5u_callee_0033057c(handle);
    (*object3)(value_f, result);
    r5u_callee_003304e0(handle);
  }

  r5u_callee_0033057c(handle);
  return;
}
