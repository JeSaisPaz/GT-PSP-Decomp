/* GT PSP EBOOT 0x002b7404 - leaf helper */
#include "r5u_core.h"

void *r5u_core_002b7404(R5uObj_002b7404_object *object, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  void *handle;
  s32 state;
  handle = GT_LOAD_FN(R5uVfn_002b7404_1, GT_LOAD_P(R5uVt_002b7404_object, object->f_0)->f_8)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  state = r5u_callee_00331fd8(value2, handle);
  if (state == 0)
  {
    handle = GT_LOAD_FN(R5uVfn_002b7404_2, GT_LOAD_P(R5uVt_002b7404_object, object->f_0)->f_28)(object);
    return handle;
  }
  return 0;
}
