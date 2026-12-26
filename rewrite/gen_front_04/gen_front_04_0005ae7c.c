/* GT PSP EBOOT 0x0005ae7c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005ae7c(GenObj_front_04_arg0_9eba0d *object, u32 *object2)
{
  u32 result;
  result = gen_callee_a3f167_0008e138(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80);
  *object2 = result;
  return gen_callee_ad98d2_0008d5e0(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80);
}
