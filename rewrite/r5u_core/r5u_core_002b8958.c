/* GT PSP EBOOT 0x002b8958 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b8958(R5uObj_002b8958_object *object, u32 value2, u8 value3, float fvalue4, float fvalue5)
{
  R5uObj_002b8958_ptr *entry;
  u32 result;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b8958_ptr, object->f_0), entry == 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(R5uVfn_002b8958_1, GT_LOAD_P(R5uVt_002b8958_ptr, entry->f_0)->f_1c)(entry, object, value2, value3, fvalue4, fvalue5);
  return result;
}
