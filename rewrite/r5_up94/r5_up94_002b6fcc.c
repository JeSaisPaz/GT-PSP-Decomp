/* GT PSP EBOOT 0x002b6fcc - leaf helper */
#include "r5_up94.h"
#include "../include/gt_div.h"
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

u32 r5_up94_002b6fcc(u32 source, u32 unused, u32 key, s32 index, u32 flag, float input, float target)
{
  GenObj_up94_002b6fcc_tmp *node;
  void *desc;
  u32 status;
  (void) unused;
  node = callee_002cfc5c(key);
  if ((node != 0) && ((status = node->f_10, status != 0)))
  {
    if (index < 0)
    {
      index = (s32) gt_urem((u32) callee_0031acc8(), status);
    }
    if ((u32) index < status)
    {
      desc = callee_002cfb5c(node->f_14[index]);
      return callee_002b6de0(source, desc, flag & 0xff, input, target);
    }
  }
  return 0;
}
