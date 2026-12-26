/* GT PSP EBOOT 0x002b29b0 - leaf helper */
#include "r5_up90.h"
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

s32 *fn_str_getmicrosecond_002b29b0(s32 *source_object)
{
  GenFrame_002b29b0 frame;
  void *data_ptr;
  s32 status;
  callee_00265b3c(frame.f_20, gen_arrs8_004b0170);
  data_ptr = callee_583cf8_00257c20(0x38, 4);
  callee_0027a914(data_ptr, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , data_ptr);
  callee_00272ab4(source_object, frame.f_1c);
  callee_00265d68(frame.f_20);
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004b0178);
  }
  callee_00382fb0(status, gen_str_004b0180, gen_code_002b2964);
  return source_object;
}
