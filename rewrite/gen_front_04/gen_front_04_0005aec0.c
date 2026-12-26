/* GT PSP EBOOT 0x0005aec0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005aec0(GenObj_front_04_arg0_9eba0d *object, u32 value2, u32 value3)
{
  return gen_callee_6d83ed_0008d838(((void *) GT_LOAD_P(void, object->f_0)) + 0x3f80, value2, value3);
}
