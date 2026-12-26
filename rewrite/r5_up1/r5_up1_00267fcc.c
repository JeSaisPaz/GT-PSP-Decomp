/* GT PSP EBOOT 0x00267fcc - leaf helper */
#include "r5_up1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up1_00267fcc(GenObj_up1_arg0_78b684 *value)
{
  return *((u32 *) (((void *) GT_LOAD_P(void, value->f_14_ptr)) + (-0xc)));
}
