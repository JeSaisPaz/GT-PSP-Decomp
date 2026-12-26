/* GT PSP EBOOT 0x002a2d68 - leaf helper */
#include "r5_up55.h"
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

s32 *r5_up55_002a2d68(s32 *source_object)
{
  GenFrame_002a2d68 frame;
  void *data_ptr;
  s32 status;
  s32 lock_status;
  callee_7fecae_00265b3c(frame.f_20, gen_str_004aef60);
  data_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(data_ptr, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , data_ptr);
  callee_00272ab4(source_object, frame.f_1c);
  callee_00265d68(frame.f_20);
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004aef68);
  }
  callee_00382fb0(status, gen_arru8_004aef70, gen_func_002a4088);
  lock_status = *source_object;
  if (lock_status == 0)
  {
    callee_00257b7c(gen_str_004aef68);
  }
  callee_00382fb0(lock_status, gen_str_004aef78, gen_func_002a4d20);
  return source_object;
}
