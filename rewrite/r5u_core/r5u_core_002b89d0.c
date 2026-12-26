/* GT PSP EBOOT 0x002b89d0 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b89d0(R5uObj_002b89d0_object *object, u32 value2, u32 value3, u8 value4, float fvalue5, float fvalue6)
{
  R5uObj_002b89d0_ptr *entry;
  u32 result;
  if ((object == 0) || ((entry = GT_LOAD_P(R5uObj_002b89d0_ptr, object->f_0), entry == 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(R5uVfn_002b89d0_1, GT_LOAD_P(R5uVt_002b89d0_ptr, entry->f_0)->f_30)(entry, object, value2, value3, value4, gt_ptr_from_u32(value3), fvalue5, fvalue6);
  return result;
}
