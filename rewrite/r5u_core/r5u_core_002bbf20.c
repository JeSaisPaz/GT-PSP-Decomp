/* GT PSP EBOOT 0x002bbf20 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bbf20(R5uObj_002bbf20_value *value, void (*object2)(u32))
{
  R5uObj_002bbf20_ptr *entry;
  u32 result;
  void *handle;
  handle = ((void *) value) + 0xc;
  r5u_callee_003304e0(handle);
  entry = GT_LOAD_P(R5uObj_002bbf20_ptr, value->f_4);
  while (entry != 0)
  {
    result = entry->f_0;
    entry = GT_LOAD_P(R5uObj_002bbf20_ptr, entry->f_8);
    r5u_callee_0033057c(handle);
    (*object2)(result);
    r5u_callee_003304e0(handle);
  }

  return r5u_callee_0033057c(handle);
}
