/* GT PSP EBOOT 0x002af774 - leaf helper */
#include "r5u_core.h"

u64 r5u_core_002af774(R5uObj_002af774_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  (void) value2;
  (void) value3;
  (void) value4;
  R5uObj_002af774_ptr *entry;
  s32 offset;
  u64 result;
  offset = value->f_2c;
  entry = GT_LOAD_P(R5uObj_002af774_ptr, GT_LOAD_P(GT_PTR32(R5uObj_002af774_ptr), value->f_28)[offset]);
  result = 0;
  if ((entry != 0) && ((result = 0, offset < value->f_24)))
  {
    result = GT_LOAD_FN(R5uVfn_002af774_1, GT_LOAD_P(R5uVt_002af774_ptr, entry->f_0)->f_58)(entry, 0, 0, 0, value5, fvalue6);
    offset = value->f_2c;
  }
  value->f_2c = offset + 1;
  return result;
}
