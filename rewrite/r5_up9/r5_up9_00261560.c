/* GT PSP EBOOT 0x00261560 - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up9_00261560(GenObj_up9_arg0_0f5940 *object)
{
  object->f_4_u8 = 8;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004ce9d0);
  object->f_4 = object->f_4 & 0xff;
  return;
}
