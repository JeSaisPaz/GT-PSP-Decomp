/* GT PSP EBOOT 0x002b8c1c - leaf helper */
#include "r5u_core.h"

void r5u_core_002b8c1c(R5uObj_002b8c1c_object *object)
{
  R5uObj_002b8c1c_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b8c1c_ptr, object->f_0), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002b8c1c_1, GT_LOAD_P(R5uVt_002b8c1c_ptr, entry->f_0)->f_28)(entry, object);
  return;
}
