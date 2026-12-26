/* GT PSP EBOOT 0x002880b4 - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up36_002880b4(s32 source, u8 input)
{
  GenObj_up36_002880b4_tmp *node;
  node = callee_00257c20(0xc, 4);
  if ((node != (void *)(__INTPTR_TYPE__)(-8)))
  {
    node->f_8 = input;
  }
  callee_00358078(node, source + 0x6c);
  return;
}
