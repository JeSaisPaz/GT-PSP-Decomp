/* GT PSP EBOOT 0x000ca978 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r2_rem_000ca978_op(void)
{
  s32 word;
  word = gen_data_004e5bc8;
  gen_data_004e5bc8 = gen_data_004e5bc8 + 1;
  return word;
}
