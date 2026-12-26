/* GT PSP EBOOT 0x002be7d8 - leaf helper */
#include "r5_up117.h"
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

u32 r5_up117_002be7d8(GenObj_up117_arg0_0efd6d *source_object, u32 source)
{
  s32 status;
  u32 flags;
  s32 byte_position;
  GenObj_up117_002be7d8_ptr *node;
  GenObj_up117_002be7d8_tmp4 *next_node;
  next_node = GT_LOAD_P(GenObj_up117_002be7d8_tmp4, source_object->f_0);
  status = callee_002be6c8(source_object);
  node = (void *) (&next_node->f_8);
  if (status < 1)
  {
    flags = 0;
  }
  else
  {
    byte_position = 0;
    if (source == next_node->f_8)
    {
      flags = 1;
    }
    else
    {
      do
      {
        byte_position = byte_position + 1;
        node = (GenObj_up117_002be7d8_ptr *) (((u8 *) node) + ((u32) node->f_2));
        if (status == byte_position)
        {
          return 0;
        }
        flags = 1;
      }
      while (node->f_0 != source);
    }
  }
  return flags;
}
