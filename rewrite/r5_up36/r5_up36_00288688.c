/* GT PSP EBOOT 0x00288688 - leaf helper */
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

s32 r5_up36_00288688(GenObj_up36_arg0_c1c26d *source)
{
  GenObj_up36_00288688_tmp *node;
  node = GT_LOAD_P(GenObj_up36_00288688_tmp, source->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  node = GT_LOAD_P(GenObj_up36_00288688_tmp, node->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
  }
  return (node->f_20 - node->f_1c) >> 2;
}
