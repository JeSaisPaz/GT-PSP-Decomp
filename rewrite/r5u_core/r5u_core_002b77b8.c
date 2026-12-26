/* GT PSP EBOOT 0x002b77b8 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b77b8(R5uObj_002b77b8_object *object, u32 value2, u32 value3)
{
  R5uObj_002b77b8_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b77b8_ptr, object->f_0), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002b77b8_1, GT_LOAD_P(R5uVt_002b77b8_ptr, entry->f_0)->f_60)(entry, object, value2, value3);
  return;
}
