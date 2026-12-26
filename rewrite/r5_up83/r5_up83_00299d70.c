/* GT PSP EBOOT 0x00299d70 - leaf helper */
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

void r5_up83_00299d70(void *source)
{
  GenFrame_00299d70 frame;
  GenObj_up83_00299d70_tmp *node;
  u32 outcome;
  frame.f_20[0] = callee_20ae4b_00299cb0(0);
  callee_00257ab8(source, frame.f_20);
  node = callee_e4680e_00299cb0(0);
  if (node->f_7c == '\0')
  {
    outcome = callee_20ae4b_00299cb0(0);
    callee_00298340(outcome);
  }
  return;
}
