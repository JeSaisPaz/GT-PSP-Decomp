/* GT PSP EBOOT 0x002b7ef8 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b7ef8(R5uObj_002b7ef8_object *object, u8 value2)
{
  R5uObj_002b7ef8_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b7ef8_ptr, object->f_0), entry == 0)))
  {
    return;
  }
  GT_LOAD_FN(R5uVfn_002b7ef8_1, GT_LOAD_P(R5uVt_002b7ef8_ptr, entry->f_0)->f_78)(entry, object, value2);
  return;
}
