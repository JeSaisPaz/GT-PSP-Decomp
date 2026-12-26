/* GT PSP EBOOT 0x002b7678 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b7678(R5uObj_002b7678_object *object)
{
  R5uObj_002b7678_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b7678_ptr, object->f_0), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002b7678_1, GT_LOAD_P(R5uVt_002b7678_ptr, entry->f_0)->f_44)(entry, object);
  return;
}
