/* GT PSP EBOOT 0x0008b374 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_0008b374(GenObj_front_08_arg0_9eba0d *object, u32 value2, u32 value3)
{
  return gt_ptr_from_u32(gen_callee_933af9_0008ae48(GT_LOAD_P(void, object->f_0), value2, value3));
}
