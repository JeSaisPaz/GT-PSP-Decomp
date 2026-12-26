/* GT PSP EBOOT 0x002baa40 - leaf helper */
#include "r5_up97.h"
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

void r5_up97_002baa40(s32 source, GenObj_up97_arg1_1e14fe *input)
{
  GenObj_up97_arg1_1e14fe *node;
  GenObj_up97_arg1_1e14fe *next_node;
  source = source + 0x144;
  node = callee_002bb868(source);
  if (node != 0)
  {
    if (input->f_6 < node->f_6)
    {
      callee_002bb7d4(source, input);
      return;
    }
    while (next_node = callee_002bb6f0(source, node), (next_node != 0) && (next_node->f_6 <= input->f_6))
    {
      node = next_node;
    }

  }
  callee_002bb770(source, node, input);
  return;
}
