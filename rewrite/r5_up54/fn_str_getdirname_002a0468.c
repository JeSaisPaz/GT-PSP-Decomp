/* GT PSP EBOOT 0x002a0468 - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

s32 *fn_str_getdirname_002a0468(s32 *source_object)
{
  GenFrame_002a0468 frame;
  void *data_ptr;
  s32 status;
  s32 lock_status;
  s32 match_status;
  s32 lookup_status;
  s32 branch_status;
  s32 check_status;
  callee_00265b3c(frame.f_20, gen_arrs8_004aecdc);
  data_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(data_ptr, frame.f_20);
  GT_STORE_P(frame.f_1c[0] , data_ptr);
  callee_00272ab4(source_object, frame.f_1c);
  callee_00265d68(frame.f_20);
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004aece4);
  }
  callee_00382fb0(status, gen_str_004aecec, gen_func_002a175c);
  lock_status = *source_object;
  if (lock_status == 0)
  {
    callee_00257b7c(gen_str_004aece4);
  }
  callee_00382fb0(lock_status, gen_str_004aecf8, gen_func_002a13c4);
  match_status = *source_object;
  if (match_status == 0)
  {
    callee_00257b7c(gen_str_004aece4);
  }
  callee_00382fb0(match_status, gen_str_004aed04, gen_func_002a0b5c);
  lookup_status = *source_object;
  if (lookup_status == 0)
  {
    callee_00257b7c(gen_str_004aece4);
  }
  callee_00382fb0(lookup_status, gen_str_004aed10, gen_func_002a0a54);
  branch_status = *source_object;
  if (branch_status == 0)
  {
    callee_00257b7c(gen_str_004aece4);
  }
  callee_00382fb0(branch_status, gen_str_004aed1c, gen_func_002a09b8);
  check_status = *source_object;
  if (check_status == 0)
  {
    callee_00257b7c(gen_str_004aece4);
  }
  callee_00382fb0(check_status, gen_str_004aed2c, gen_func_002a08e0);
  return source_object;
}
