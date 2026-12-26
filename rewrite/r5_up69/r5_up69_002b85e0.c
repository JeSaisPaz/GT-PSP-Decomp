/* GT PSP EBOOT 0x002b85e0 - leaf helper */
#include "r5_up69.h"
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

void r5_up69_002b85e0(GenObj_up69_arg0_670e98 *object)
{
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004d21c0);
  GT_STORE_P(object->f_8_ptr3 , (void *) object);
  GT_STORE_P(object->f_4_ptr2 , (void *) GT_LOAD_P(void, gen_ptr_0057318c));
  GT_STORE_P(gen_ptr_0057318c , &object->f_4);
  return;
}
