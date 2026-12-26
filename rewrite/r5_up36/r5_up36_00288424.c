/* GT PSP EBOOT 0x00288424 - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

s32 r5_up36_00288424(GenObj_up36_arg0_724781 *source)
{
  GenObj_up36_00288424_tmp *node;
  GenObj_up36_00288424_tmp2 *next_node;
  u32 flags;
  s32 byte_position;
  s32 bits;
  u32 limit;
  byte_position = GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50)->f_1c;
  GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50)->f_1c = byte_position + 1;
  node = GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_30);
  bits = GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50)->f_1c;
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  node = GT_LOAD_P(GenObj_up36_00288424_tmp, node->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
    limit = 0;
  }
  else
  {
    limit = node->f_14;
  }
  if (((s32) limit) < ((s32) (((u32) bits))))
  {
    node = GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_30);
    if (node == 0)
    {
      callee_00257b7c(gen_str_004adcc0);
      next_node = (void *) GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50);
    }
    else
    {
      next_node = (void *) GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50);
    }
    node = GT_LOAD_P(GenObj_up36_00288424_tmp, node->f_30);
    flags = next_node->f_1c;
    if (node == 0)
    {
      callee_00257b7c(gen_str_004adcc8);
    }
    node->f_14 = flags;
    node = GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50);
  }
  else
  {
    node = GT_LOAD_P(GenObj_up36_00288424_tmp, source->f_50);
  }
  node->f_20 = 1;
  return byte_position;
}
