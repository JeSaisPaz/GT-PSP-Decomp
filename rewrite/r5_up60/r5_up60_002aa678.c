/* GT PSP EBOOT 0x002aa678 - leaf helper */
#include "r5_up60.h"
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

void r5_up60_002aa678(s32 value, u32 value2, void *value3)
{
  GenFrame_002aa678 frame;
  (void) value2;
  gen_callee_c80f7b_0026572c(frame.f_38, gt_ptr_from_u32(value2));
  gen_callee_37e007_002aa214(frame.f_34, value3);
  frame.f_30 = gen_callee_fa0c9d_00431350(value + 0x24, frame.f_38);
  gen_callee_3403e7_002579ec(frame.f_34);
  gen_callee_00f46b_00265d68(frame.f_38);
  return;
}
