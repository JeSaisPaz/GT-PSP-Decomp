/* GT PSP EBOOT 0x0008d838 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008d838(GenObj_front_08_arg0_9eba0d *object, u32 value2, u32 value3)
{
  return (u8) (gen_callee_5a7ee4_0008d7b4(GT_LOAD_P(void, object->f_0), value2, value3));
}
