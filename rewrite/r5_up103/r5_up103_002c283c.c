/* GT PSP EBOOT 0x002c283c - leaf helper */
#include "r5_up103.h"
#include "../include/gt_fpu.h"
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

GenObj_up103_002c283c_ptr *r5_up103_002c283c(float source, float input_f, u32 target, void *payload, u8 owner)
{
  u32 input = gt_fpu_bits(input_f);
  GenObj_up103_002c283c_ptr *node;
  if (payload != 0)
  {
    node = 0;
    callee_003304e0(gen_arru8_004fbccc);
    if ((gen_data_004fbd0c != 0) && ((node = callee_003277d8(gen_arru8_004fbcf4, 0), node != 0)))
    {
      callee_002c2658(node);
    }
    callee_bdf83c_0033057c(gen_arru8_004fbccc);
    if (node != 0)
    {
      node->f_0 = target;
      callee_00378830(((void *) node) + 0x5c, payload, 0x3ff);
      callee_002c0e60(source, node);
      node->f_2598 = input;
      node->f_25b0 = owner;
      callee_002c27b0(node);
      return node;
    }
  }
  return 0;
}
