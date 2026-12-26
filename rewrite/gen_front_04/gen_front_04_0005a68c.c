/* GT PSP EBOOT 0x0005a68c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005a68c(GenObj_front_04_arg0_9eba0d *object, u32 value2, u32 value3, u32 value4)
{
  u32 result;
  (void) value2;
  result = gen_callee_90ed84_0008d644(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80);
  return gen_callee_e9c709_0008d854(result, value3, value4);
}
