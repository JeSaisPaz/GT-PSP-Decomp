/* GT PSP EBOOT 0x002b8608 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b8608(R5uObj_002b8608_object *object, u32 value2)
{
  volatile u32 result;
  R5uObj_002b8608_ptr *entry;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b8608_ptr, object->f_0), entry == 0)))
  {
    result = 0;
  }
  else
  {
    result = GT_LOAD_FN(R5uVfn_002b8608_1, GT_LOAD_P(R5uVt_002b8608_ptr, entry->f_0)->f_1c)(entry, object, value2);
  }
  return result;
}
