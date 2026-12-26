/* GT PSP EBOOT 0x00297acc - leaf helper */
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

void r5_up82_00297acc(s32 source, u32 input)
{
  GenObj_up82_00297acc_tmp *node;
  callee_763173_003304e0(source + 0x4c);
  node = callee_00257c20(0xc, 4);
  if ((node != (void *)(__INTPTR_TYPE__)(-8)))
  {
    node->f_8 = input;
  }
  callee_00358078(node, source + 0x24);
  callee_811320_0033057c(source + 0x4c);
  return;
}
