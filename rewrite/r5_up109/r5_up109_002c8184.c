/* GT PSP EBOOT 0x002c8184 - leaf helper */
#include "r5_up109.h"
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

void r5_up109_002c8184(GenObj_up109_arg0_aa0c08 *source_object)
{
  void *data_ptr;
  s32 status;
  data_ptr = callee_0c0786_0035e344(0xd4);
  callee_002c773c(data_ptr);
  GT_STORE_P(source_object->f_0_ptr1 , data_ptr);
  if ((gen_u8_00573240 == '\0') && ((status = callee_0036041c(gen_arrs8_00573240), status != 0)))
  {
    GT_STORE_P(gen_ptr_00573248 , gen_tbl_004d2a70);
    callee_00360494(gen_arru8_00573240);
  }
  GT_STORE_P(source_object->f_4 , gen_arru8_00573248);
  return;
}
