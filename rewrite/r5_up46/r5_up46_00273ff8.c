/* GT PSP EBOOT 0x00273ff8 - leaf helper */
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

void r5_up46_00273ff8(GenObj_up46_arg0_c77ae2 *source)
{
  GenObj_up46_00273ff8_tmp *node;
  callee_002578b8();
  node = (void *) GT_LOAD_P(void, source->f_10_ptr);
  if (node == 0)
  {
    return;
  }
  source->f_10 = 0;
  callee_00421bfc(node, node->f_8);
  callee_00257c54(node, 0x240, 4);
  return;
}
