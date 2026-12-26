/* GT PSP EBOOT 0x002b761c - leaf helper */
#include "r5u_core.h"

void r5u_core_002b761c(R5uObj_002b761c_object *object, u32 value2)
{
  R5uObj_002b761c_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b761c_ptr, object->f_0), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002b761c_1, GT_LOAD_P(R5uVt_002b761c_ptr, entry->f_0)->f_3c)(entry, object, value2);
  return;
}
