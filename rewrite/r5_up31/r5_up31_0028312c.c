/* GT PSP EBOOT 0x0028312c - leaf helper */
#include "r5_up31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up31_0028312c(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0028312c frame;
  GenObj_up31_0028312c_ptr *entry;
  s32 state;
  frame.f_30 = value2;
  gen_callee_39bb40_00272aac(frame.f_2c, &frame.f_30);
  entry = gen_callee_0c0786_0035e344(0xc);
  GT_STORE_P(entry->f_0 , gen_tbl_004cdf30);
  gen_callee_d4a319_00272aa0(((void *) entry) + 4);
  GT_STORE_P(entry->f_0 , gen_tbl_004d0168);
  gen_callee_51057c_0025eab8(&entry->f_8);
  state = entry->f_8;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ad8c4);
  }
  gen_callee_d1d0ff_002601f4(state, frame.f_2c, value3, value4);
  gen_callee_a624d2_002811cc(value, entry);
  gen_callee_3403e7_002579ec(frame.f_2c);
  return value;
}
