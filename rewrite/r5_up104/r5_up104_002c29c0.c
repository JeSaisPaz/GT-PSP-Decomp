/* GT PSP EBOOT 0x002c29c0 - leaf helper */
#include "r5_up104.h"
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

void r5_up104_002c29c0(s32 source)
{
  s32 byte_position;
  GenObj_up104_002c29c0_ptr *node;
  node = (void *) gen_arrs32_004fbd90;
  byte_position = 0;
  do
  {
    byte_position = byte_position + 1;
    if (source == node->f_0)
    {
      callee_00324c44(node->f_8);
      return;
    }
    node = ((void *) node) + 0x1c;
  }
  while (byte_position != 6);
  callee_b4dd01_0031799c(gt_ptr_from_u32(source));
  return;
}
