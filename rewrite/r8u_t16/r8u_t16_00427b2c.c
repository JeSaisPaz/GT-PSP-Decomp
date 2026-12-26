/* GT PSP EBOOT 0x00427b2c - leaf helper */
#include "r8u_t16.h"

void r8u_t16_00427b2c(GenObj_t16_arg0_cd5d40 *value, u32 value2, GenObj_t16_arg2_3effcb *object3)
{
  u32 word;
  (void) value2;
  gen_callee2_0026572c(value, gt_ptr_from_u32(value2));
  word = object3->f_4;
  value->f_4 = object3->f_0;
  value->f_8 = word;
  gen_callee_00384f44(((void *) value) + 0xc, ((void *) object3) + 8);
  value->f_10 = object3->f_c;
  return;
}
