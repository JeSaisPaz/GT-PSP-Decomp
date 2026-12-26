/* GT PSP EBOOT 0x002cd040 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd040(float *object)
{
  /* the 9th float (object[0x18]) is the stack argument; a0 still holds object at the call */
  gen_callee_0034c9ec(object[0x10], object[0x11], object[0x12], gt_fpu_add(object[0x10], object[0x13]), gt_fpu_add(object[0x11], object[0x14]), gt_fpu_add(object[0x12], object[0x15]), object[0x16], object[0x17], object, object[0x18]);
  return;
}
