/* GT PSP EBOOT 0x002af690 - leaf helper */
#include "r5u_core.h"

u64 r5u_core_002af690(R5uObj_002af690_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  (void) value2;
  (void) value3;
  (void) value4;
  R5uObj_002af690_ptr *entry;
  s32 offset;
  u64 result;
  offset = value->f_2c;
  entry = GT_LOAD_P(R5uObj_002af690_ptr, GT_LOAD_P(GT_PTR32(R5uObj_002af690_ptr), value->f_28)[offset]);
  result = 0;
  if ((entry != 0) && ((result = 0, offset < value->f_24)))
  {
    result = GT_LOAD_FN(R5uVfn_002af690_1, GT_LOAD_P(R5uVt_002af690_ptr, entry->f_0)->f_40)(entry, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x2c))), 0, 0, gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
    offset = value->f_2c;
  }
  value->f_2c = offset + 1;
  return result;
}
