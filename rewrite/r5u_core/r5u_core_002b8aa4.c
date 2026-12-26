/* GT PSP EBOOT 0x002b8aa4 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b8aa4(R5uObj_002b8aa4_object *object, u32 value2)
{
  R5uObj_002b8aa4_ptr *entry;
  u32 result;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b8aa4_ptr, object->f_0), entry == 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(R5uVfn_002b8aa4_1, GT_LOAD_P(R5uVt_002b8aa4_ptr, entry->f_0)->f_4c)(entry, object, value2);
  return result;
}
