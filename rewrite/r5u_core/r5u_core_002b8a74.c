/* GT PSP EBOOT 0x002b8a74 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b8a74(R5uObj_002b8a74_object *object, u32 value2)
{
  R5uObj_002b8a74_ptr *entry;
  u32 result;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b8a74_ptr, object->f_0), entry == 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(R5uVfn_002b8a74_1, GT_LOAD_P(R5uVt_002b8a74_ptr, entry->f_0)->f_48)(entry, object, value2);
  return result;
}
