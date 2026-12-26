/* GT PSP EBOOT 0x000814a8 - leaf helper */
#include "gen_sg2_chunk3.h"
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

u64 gen_sg2_chunk3_000814a8(GenObj_sg2_chunk3_arg0_d3f2f3 *value)
{
  GenObj_sg2_chunk3_000814a8_tmp *entry;
  u32 word;
  u32 word2;
  GenObj_sg2_chunk3_000814a8_tmp *state;
  word = 0;
  state = (GenObj_sg2_chunk3_000814a8_tmp *)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_000814a8_1, value->f_c)->f_40;
  word2 = 0;
  if (((u32)(__INTPTR_TYPE__) state) != 0)
  {
    entry = GT_LOAD_P(GenObj_sg2_chunk3_000814a8_tmp, state->f_30);
    word2 = entry->f_14;
    word = (u32) entry->f_13;
  }
  return (((u64) word2) << 32) | ((u32) word);
}
