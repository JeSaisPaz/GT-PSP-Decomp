/* GT PSP EBOOT 0x002cdb14 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cdb14(GenObj_2c_a_arg0_eb6779 *value, float fvalue2)
{
  gen_callee_0034b3b0((((void *) value) + (value->f_1c0 * 0x50)) + 0x80, fvalue2);
  gen_callee_0034a994(value, ((void *) value) + 0x40, (((void *) value) + (value->f_1c0 * 0x50)) + 0x80);
  return;
}
