/* GT PSP EBOOT 0x0029852c - leaf helper */
#include "r5_up82.h"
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

s32 r5_up82_0029852c(GenObj_up82_arg0_5042fe *source)
{
  void *start_ptr;
  GenObj_up82_0029852c_tmp2 *node;
  callee_a875ed_003304e0(((void *) source) + 0x4c);
  node = GT_LOAD_P(GenObj_up82_0029852c_tmp2, source->f_74);
  if (node == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae5e0);
  }
  start_ptr = GT_LOAD_P(void, node->f_14_ptr);
  node = GT_LOAD_P(GenObj_up82_0029852c_tmp2, node->f_18);
  callee_bdf83c_0033057c(((void *) source) + 0x4c);
  return ((u32) (((s32) (((u8 *) node) - ((u8 *) start_ptr))) >> 2));
}
