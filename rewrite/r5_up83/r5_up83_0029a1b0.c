/* GT PSP EBOOT 0x0029a1b0 - leaf helper */
#include "r5_up83.h"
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

float r5_up83_0029a1b0(GenObj_up83_arg0_b3f567 *source)
{
  u8 *p = (u8 *) GT_LOAD_P(void, source->f_24_ptr3);
  GenObj_up83_0029a1b0_ptr *node;
  p += (8u - gt_ptr_misalign(p, 8u)) & 7u;
  node = (GenObj_up83_0029a1b0_ptr *) p;
  GT_STORE_P(source->f_24_ptr3 , (void *) (p + 8));
  return callee_0036dec8(node->f_0, node->f_4);
}
