/* GT PSP EBOOT 0x0028a1a4 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up37_0028a1a4(GenObj_up37_arg0_5c367b *source)
{
  GenObj_up37_0028a1a4_tmp *node;
  callee_0028a0e8(source, 0);
  node = callee_00257c20(0xc, 4);
  if ((node != (void *)(__INTPTR_TYPE__)(-8)))
  {
    node->f_8 = source->f_50;
  }
  callee_00358078(node, ((void *) source) + 0x54);
  GT_LOAD_P(GenObj_up37_GenObjNest_0028a1a4_1, source->f_60)->f_8 = GT_LOAD_P(GenObj_up37_GenObjNest_0028a1a4_1, source->f_60)->f_8 + 1;
  return;
}
