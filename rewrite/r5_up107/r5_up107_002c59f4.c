/* GT PSP EBOOT 0x002c59f4 - leaf helper */
#include "r5_up107.h"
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

GenObj_up107_002c59f4_tmp2 *r5_up107_002c59f4(u32 source, u32 input)
{
  s32 status;
  GenObj_up107_002c59f4_tmp2 *node;
  node = 0;
  status = callee_002c59a4(source, input);
  if (status == 0)
  {
    node = callee_0035e344(0x40);
    callee_002cf8e4(node);
    node->f_10 = source;
    node->f_14 = input;
    callee_0031bbec(gen_arru8_004fc114, node);
  }
  return node;
}
