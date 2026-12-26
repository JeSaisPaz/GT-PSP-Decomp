/* GT PSP EBOOT 0x002cda3c - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cda3c(GenObj_2c_a_arg0_eb6779 *value, void *value2)
{
  GenFrame_002cda3c frame;
  gen_callee_00347114(0, 0, 0, value2, frame.f_50);
  gen_callee_0034a9d4((((void *) value) + (value->f_1c0 * 0x50)) + 0x80, frame.f_50);
  gen_callee_0034a994(value, ((void *) value) + 0x40, (((void *) value) + (value->f_1c0 * 0x50)) + 0x80);
  return;
}
