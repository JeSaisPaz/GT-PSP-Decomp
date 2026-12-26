/* GT PSP EBOOT 0x002f64b8 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002f64b8(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, Arg5Object_666ef6 *object6, u32 value7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value7;
  (void) value8;
  (void) value;
  (void) value2;
  (void) value3;
  (void) value4;
  (void) value5;
  GT_LOAD_FN(Vcall_002f64b8_1, GT_LOAD_P(Vtable_002f64b8_object6, object6->ptr_0)->ptr_40)(object6, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_u32_from_ptr(object6), fvalue9, fvalue10);
  return;
}
