/* GT PSP EBOOT 0x002c400c - leaf helper */
#include "r5_up105.h"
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

GenObj_up105_002c400c_ptr *r5_up105_002c400c(float source, float input, float target, u32 payload, void *owner, u32 context)
{
  GenObj_up105_002c400c_ptr *node;
  if (owner != 0)
  {
    node = 0;
    callee_003304e0(gen_arru8_004fbd30);
    if ((gen_data_004fbd70 != 0) && ((node = callee_003277d8(gen_arru8_004fbd58, 0), node != 0)))
    {
      callee_002c31b4(node);
    }
    callee_0033057c(gen_arru8_004fbd30);
    if (node != 0)
    {
      node->f_0 = payload;
      callee_00378830(((void *) node) + 0x34, owner, 0x3ff);
      callee_002c35f8(source, node);
      node->f_550 = input;
      node->f_564 = (u8) (context & 0xff);
      callee_002c29f4(target, node);
      callee_002c3f94(node);
      return node;
    }
  }
  return 0;
}
