/* GT PSP EBOOT 0x002af70c - leaf helper */
#include "r5u_core.h"

float r5u_core_002af70c(R5uObj_002af70c_value *value, u32 value2, u32 value3, u32 value4, float fvalue5, u32 value6, u32 value7)
{
  (void) value2;
  R5uObj_002af70c_ptr *entry;
  s32 offset;
  float result;
  result = 0.0f;
  offset = value->f_2c;
  entry = GT_LOAD_P(R5uObj_002af70c_ptr, GT_LOAD_P(GT_PTR32(R5uObj_002af70c_ptr), value->f_28)[offset]);
  if ((entry != 0) && (offset < value->f_24))
  {
    result = GT_LOAD_FN(R5uVfn_002af70c_1, GT_LOAD_P(R5uVt_002af70c_ptr, entry->f_0)->f_54)(entry, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x2c))), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), fvalue5, value6, value7);
    offset = value->f_2c;
  }
  value->f_2c = offset + 1;
  return result;
}
