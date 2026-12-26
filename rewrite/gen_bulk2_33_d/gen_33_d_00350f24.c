/* GT PSP EBOOT 0x00350f24 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_00350f24(GenObj_33_d_arg0_cd63f9 *object, u32 value2, u32 value3)
{
  object->f_0 = value2;
  object->f_4 = value3;
  gen_callee_00350e98(object, 0x200);
  return;
}
