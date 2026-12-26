/* GT PSP EBOOT 0x0027410c - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up46_0027410c(GenObj_up46_arg0_794b71 *source_object)
{
  GenObj_up46_0027410c_tmp *node;
  node = GT_LOAD_P(GenObj_up46_0027410c_tmp, source_object->f_10);
  GT_STORE_P(source_object->f_0 , gen_tbl_004cfc58);
  if (node != 0)
  {
    callee_00421bfc(node, node->f_8);
    callee_00257c54(node, 0x240, 4);
  }
  callee_00257b5c(source_object);
  return;
}
