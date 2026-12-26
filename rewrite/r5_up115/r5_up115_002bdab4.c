/* GT PSP EBOOT 0x002bdab4 - leaf helper */
#include "r5_up115.h"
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

u32 r5_up115_002bdab4(GenObj_up115_arg0_3bedea *source, s32 input)
{
  s32 status;
  u32 flags;
  u32 byte_position;
  GenObj_up115_002bdab4_tmp4 *node;
  s32 *data_ptr;
  if ((source->f_3e & 1) == 0)
  {
    flags = 0;
    if (source->f_3c != 0)
    {
      node = (void *) GT_LOAD_P(void, source->f_38_ptr);
      data_ptr = (void *) (((void *) node) + 0x34);
      if (input != node->f_8)
      {
        byte_position = 0;
        do
        {
          node = ((void *) node) + 0x2c;
          byte_position = byte_position + 1;
          if (source->f_3c <= byte_position)
          {
            return 0;
          }
          status = *data_ptr;
          data_ptr = (s32 *) (((u8 *) data_ptr) + 44);
        }
        while (status != input);
      }
      callee_4a305f_002be2ec(node, 0);
      flags = 1;
    }
  }
  else
  {
    callee_363f44_002be2ec(source->f_38, 0);
    flags = 0;
  }
  return flags;
}
