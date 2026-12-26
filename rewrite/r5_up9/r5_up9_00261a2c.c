/* GT PSP EBOOT 0x00261a2c - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up9_00261a2c(GenObj_up9_arg0_2a647a *object, u32 value2)
{
  object->f_4_u8 = 0xd;
  object->f_8 = value2;
  object->f_4 = object->f_4 & 0xff;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cea98);
  return;
}
