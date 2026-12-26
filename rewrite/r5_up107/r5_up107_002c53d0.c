/* GT PSP EBOOT 0x002c53d0 - leaf helper */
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

u32 r5_up107_002c53d0(u32 source, u32 input, s32 *source_object, s32 *target_object)
{
  s32 status;
  GenObj_up107_002c53d0_ptr *node;
  s32 byte_position;
  (void) source;
  node = (GenObj_up107_002c53d0_ptr *) GT_LOAD_P(GenObj_up107_002c59a4_ptr, gen_ptr_004fc118);
  while (1)
  {
    if (node == 0)
    {
      *source_object = 0;
      *target_object = -1;
      return 0;
    }
    byte_position = node->f_0;
    status = callee_002cf798(byte_position, input);
    if ((-1) < status)
      break;
    node = GT_LOAD_P(GenObj_up107_002c53d0_ptr, node->f_8);
  }

  *source_object = byte_position + 0x28;
  *target_object = status;
  return 1;
}
