/* GT PSP EBOOT 0x002b8b0c - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b8b0c(R5uObj_002b8b0c_object *object, u32 value2, u32 value3)
{
  R5uObj_002b8b0c_ptr *entry;
  u32 result;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b8b0c_ptr, object->f_0), entry == 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(R5uVfn_002b8b0c_1, GT_LOAD_P(R5uVt_002b8b0c_ptr, entry->f_0)->f_54)(entry, object, value2, value3);
  return result;
}
