/* GT PSP EBOOT 0x002f0604 - leaf helper */
#include "gen_bulk2_2c_f.h"

u32 gen_2c_f_002f0604(u32 value, GenObj_2c_f_arg1_7f453f *value2)
{
  gen_callee_0034a360(value2->f_4 * 0.017453292f, *((float *) (((void *) value2) + 0x10)), *((float *) (((void *) value2) + 0x8)), *((float *) (((void *) value2) + 0xc)), gt_ptr_from_u32(value));
  return value;
}
