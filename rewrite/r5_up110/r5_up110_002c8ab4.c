/* GT PSP EBOOT 0x002c8ab4 - leaf helper */
#include "r5_up110.h"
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

void r5_up110_002c8ab4(GenObj_up110_arg0_aa0c08 *source_object)
{
  void *data_ptr;
  s32 status;
  data_ptr = callee_0035e344(0x35c);
  callee_002c82bc(data_ptr);
  GT_STORE_P(source_object->f_0_ptr1 , data_ptr);
  if ((gen_u8_00573250 == '\0') && ((status = callee_0036041c(gen_arrs8_00573250), status != 0)))
  {
    GT_STORE_P(gen_ptr_00573258 , gen_tbl_004d2af8);
    callee_00360494(gen_arru8_00573250);
  }
  GT_STORE_P(source_object->f_4 , gen_arru8_00573258);
  return;
}
