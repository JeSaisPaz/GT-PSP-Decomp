/* GT PSP EBOOT 0x002b5bf4 - leaf helper */
#include "r5_up92.h"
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

void r5_up92_002b5bf4(GenObj_up92_arg0_49adb3 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d1f48);
  GT_STORE_P(object->f_8_ptr1 , object);
  GT_STORE_P(object->f_4 , GT_LOAD_P(void, gen_ptr_0057317c));
  GT_STORE_P(gen_ptr_0057317c , &object->f_4);
  gen_callee_f6baf6_00438048(((void *) object) + 0xc, object);
  return;
}
