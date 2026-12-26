/* GT PSP EBOOT 0x002b88b4 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b88b4(R5uObj_002b88b4_object *object, u32 value2, u32 value3, u32 value4)
{
  R5uObj_002b88b4_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b88b4_ptr, object->f_0), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002b88b4_1, GT_LOAD_P(R5uVt_002b88b4_ptr, entry->f_0)->f_40)(entry, object, value2, value3, value4, value3);
  return;
}
