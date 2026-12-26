/* GT PSP EBOOT 0x0028c5b4 - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up38_0028c5b4(GenObj_up38_arg0_124e6e *source, s32 input)
{
  GenObj_up38_0028c5b4_ptr *node;
  GenObj_up38_0028c5b4_tmp *next_node;
  s32 byte_position;
  s32 slot;
  u32 size;
  slot = 0;
  byte_position = input << 2;
  do
  {
    next_node = GT_LOAD_P(GenObj_up38_0028c5b4_tmp, source->f_30);
    if (next_node == 0)
    {
      callee_00257b7c(gen_str_004ade08);
    }
    node = (void *) (((u8 *) GT_LOAD_P(GenObj_up38_0028c5b4_ptr, next_node->f_1c)) + byte_position);
    byte_position = byte_position + (-4);
  }
  while ((size = GT_LOAD_P(GenObj_up38_GenObjNest_0028c5b4_1, node->f_0)->f_4 >> 8, input != slot) && ((slot = slot + 1, size == 0)));
  return size;
}
