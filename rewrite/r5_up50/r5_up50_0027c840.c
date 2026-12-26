/* GT PSP EBOOT 0x0027c840 - leaf helper */
#include "r5_up50.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up50_0027c840(u32 source, u32 input, u32 target, u32 payload)
{
  GenFrame_0027c840 frame;
  GenObj_up50_0027c840_ptr *node;
  s32 status;
  frame.f_30 = input;
  callee_00272aac(frame.f_2c, &frame.f_30);
  node = callee_0035e344(0xc);
  GT_STORE_P(node->f_0 , gen_tbl_004cdf30);
  callee_00272aa0(((void *) node) + 4);
  GT_STORE_P(node->f_0 , gen_tbl_004d0168);
  callee_0025eab8(&node->f_8);
  status = node->f_8;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004ad4e0);
  }
  callee_002601f4(status, frame.f_2c, target, payload);
  callee_002811cc(source, node);
  callee_3403e7_002579ec(frame.f_2c);
  return source;
}
