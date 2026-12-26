/* GT PSP EBOOT 0x002af620 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002af620(R5uObj_002af620_value *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  (void) value2;
  (void) value3;
  R5uObj_002af620_ptr *entry;
  s32 offset;
  u32 result;
  result = 0;
  offset = value->f_2c;
  entry = GT_LOAD_P(R5uObj_002af620_ptr, GT_LOAD_P(GT_PTR32(R5uObj_002af620_ptr), value->f_28)[offset]);
  if ((entry != 0) && (offset < value->f_24))
  {
    result = GT_LOAD_FN(R5uVfn_002af620_1, GT_LOAD_P(R5uVt_002af620_ptr, entry->f_0)->f_3c)(entry, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x2c))), 0, value4, value5, value6, fvalue7, fvalue8, fvalue9);
    offset = value->f_2c;
  }
  value->f_2c = offset + 1;
  return result;
}
