/* GT PSP EBOOT 0x004390c8 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_004390c8(GenObj_t30_arg0_e295ef *value, void *value2, void *value3)
{
  gen_callee2_00375bac(value2, value3, ((void *) value3) + value->f_4);
  value->f_4_u32 = value->f_4 - (((s32) (((void *) value3) - ((void *) value2))) & 0xfffffffcU);
  return value2;
}
