/* GT PSP EBOOT 0x002c4f74 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c4f74(R5uObj_002c4f74_object *object, R5uObj_002c4f74_value2 *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7)
{
  void *cursor;
  GT_LOAD_FN(R5uVfn_002c4f74_1, GT_LOAD_P(R5uVt_002c4f74_object, object->f_0)->f_44)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7);
  cursor = GT_LOAD_P(void, value2->f_4);
  r5u_callee_003304e0(r5u_arru8_004fbfa0);
  r5u_callee_002d18d8(cursor + 8);
  r5u_callee_00327800(r5u_arru8_004fbfc8, cursor);
  return r5u_callee_0033057c(r5u_arru8_004fbfa0);
}
