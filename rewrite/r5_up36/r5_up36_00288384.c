/* GT PSP EBOOT 0x00288384 - leaf helper */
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

GenObj_up36_00288384_tmp *r5_up36_00288384(GenObj_up36_arg0_dc43ec *source)
{
  GenObj_up36_00288384_tmp *node;
  GenObj_up36_00288384_tmp2 *next_node;
  node = (void *) GT_LOAD_P(GenObj_up36_00288384_tmp2, source->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  node = GT_LOAD_P(GenObj_up36_00288384_tmp, node->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
  }
  next_node = GT_LOAD_P(GenObj_up36_00288384_tmp2, source->f_30);
  node = GT_LOAD_P(GenObj_up36_00288384_tmp, node->f_18);
  if (next_node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  next_node = GT_LOAD_P(GenObj_up36_00288384_tmp2, next_node->f_30);
  if (next_node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
  }
  GT_STORE_P(next_node->f_18_ptr2 , ((void *) node) + 1);
  return node;
}
