/* GT PSP EBOOT 0x0029446c - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up79_0029446c(u32 source, u32 input)
{
  GenFrame_0029446c frame;
  GenObj_up79_0029446c_ptr *node;
  node = callee_0035e344(0x14);
  GT_STORE_P(node->f_0 , gen_tbl_004cdf30);
  callee_d4a319_00272aa0(((void *) node) + 4);
  GT_STORE_P(node->f_0 , gen_tbl_004ce2b8);
  frame.f_20[0] = input;
  callee_00272aac(((void *) node) + 8, frame.f_20);
  node->f_c = 1;
  node->f_10 = 0;
  callee_002811cc(source, node);
  return source;
}
