/* GT PSP EBOOT 0x000ca2a0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r2_rem_000ca2a0_op(GenObj_rem_GenObjNest_000ca2a0_1 *value)
{
  u32 word;
  u32 word2;
  GenObj_rem_000ca2a0_ptr *entry;
  entry = GT_LOAD_P(void, value->f_4);
  word = 0;
  word2 = 0;
  if (entry != 0)
  {
    word = entry->f_0;
    word2 = entry->f_4;
  }
  return (((u64) word2) << 32) | ((u32) word);
}
