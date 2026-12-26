/* GT PSP EBOOT 0x002a03cc - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up54_002a03cc(GenObj_up54_arg0_09f99a *source_object)
{
  s8 status;
  s32 byte_position;
  GenObj_up54_002a03cc_ptr *node;
  node = GT_LOAD_P(GenObj_up54_002a03cc_ptr, source_object->f_0);
  status = node->f_0;
  byte_position = (s32) status;
  if (byte_position != 0x2f)
  {
    if (((byte_position - 0x41U) < 0x1a) || ((byte_position - 0x61U) < 0x1a))
    {
      do
      {
        node = (void *) (&node->f_1);
        status = node->f_0;
        byte_position = (s32) status;
        if ((9 < (byte_position - 0x30U)) && ((0x19 < (byte_position - 0x41U)) && (0x19 < (byte_position - 0x61U))))
          break;
      }
      while (byte_position != 0);
    }
    if ((status != ':') || (node->f_1 != '/'))
    {
      return 0;
    }
  }
  return 1;
}
