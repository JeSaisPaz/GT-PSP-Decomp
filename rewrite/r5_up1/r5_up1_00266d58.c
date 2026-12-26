/* GT PSP EBOOT 0x00266d58 - leaf helper */
#include "r5_up1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up1_00266d58(GenObj_up1_arg0_56ff2e *value)
{
  return *((u32 *) (((void *) GT_LOAD_P(void, value->f_1c_ptr)) + (-0xc)));
}
