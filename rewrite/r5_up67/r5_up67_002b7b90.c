/* GT PSP EBOOT 0x002b7b90 - leaf helper */
#include "r5_up67.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up67_002b7b90(GenObj_up67_arg0_8fb41b *object)
{
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004d2140);
  GT_STORE_P(object->f_8_ptr3 , (void *) object);
  GT_STORE_P(object->f_4_ptr2 , (void *) GT_LOAD_P(void, gen_ptr_00573188));
  GT_STORE_P(gen_ptr_00573188 , &object->f_4);
  return;
}
