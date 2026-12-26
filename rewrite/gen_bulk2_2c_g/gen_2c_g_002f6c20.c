/* GT PSP EBOOT 0x002f6c20 - leaf helper */
#include "gen_bulk2_2c_g.h"
#include "../include/gt_fpu.h"

u32 gen_2c_g_002f6c20(GenObj_2c_g_arg0_452609 *value)
{
  s32 state;
  gen_callee_00354960(gt_fpu_from_bits(value->f_20), gt_fpu_from_bits(value->f_24));
  state = gen_callee_0034ea08(((void *) value) + 0x2c);
  return (u8) (state != 0);
}
