/* GT PSP EBOOT 0x002884f8 - leaf helper */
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

void r5_up36_002884f8(GenObj_up36_arg0_f3fe05 *source, s32 input)
{
  GenObj_up36_002884f8_tmp *node;
  GenObj_up36_002884f8_tmp2 *next_node;
  u32 flags;
  s32 bits;
  u32 limit;
  GT_LOAD_P(GenObj_up36_002884f8_tmp2, source->f_50)->f_18 = GT_LOAD_P(GenObj_up36_002884f8_tmp2, source->f_50)->f_18 + input;
  node = GT_LOAD_P(GenObj_up36_002884f8_tmp, source->f_30);
  bits = GT_LOAD_P(GenObj_up36_002884f8_tmp2, source->f_50)->f_18;
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  node = GT_LOAD_P(GenObj_up36_002884f8_tmp, node->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
    limit = 0;
  }
  else
  {
    limit = node->f_10;
  }
  if (((s32) limit) < ((s32) (((u32) bits))))
  {
    node = GT_LOAD_P(GenObj_up36_002884f8_tmp, source->f_30);
    if (node == 0)
    {
      callee_00257b7c(gen_str_004adcc0);
      next_node = GT_LOAD_P(GenObj_up36_002884f8_tmp2, source->f_50);
    }
    else
    {
      next_node = GT_LOAD_P(GenObj_up36_002884f8_tmp2, source->f_50);
    }
    node = GT_LOAD_P(GenObj_up36_002884f8_tmp, node->f_30);
    flags = next_node->f_18_u32;
    if (node == 0)
    {
      callee_00257b7c(gen_str_004adcc8);
    }
    node->f_10 = flags;
  }
  if (0 < input)
  {
    GT_LOAD_P(GenObj_up36_002884f8_tmp2, source->f_50)->f_20_u8 = 1;
  }
  return;
}
