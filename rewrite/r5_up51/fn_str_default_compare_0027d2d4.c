/* GT PSP EBOOT 0x0027d2d4 - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *fn_str_default_compare_0027d2d4(void *value)
{
  GenFrame_0027d2d4 frame;
  GenObj_up51_0027d2d4_ptr *entry;
  void *handle;
  gen_callee_7fecae_00265b3c(frame.f_20, gen_str_004ad5ec);
  entry = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_4704eb_00282bdc(entry, frame.f_20);
  GT_STORE_P(entry->f_0 , gen_tbl_004d0658);
  GT_STORE_P(entry->f_14 , gen_code_0027cf14);
  handle = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_70879c_00282fa8(handle, entry);
  GT_STORE_P(frame.f_1c[0] , handle);
  gen_callee_e7f6ce_00272ab4(value, frame.f_1c);
  gen_callee_00f46b_00265d68(frame.f_20);
  return value;
}
