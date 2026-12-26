/* GT PSP EBOOT 0x000f99d0 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_000f99d0(void *object1)
{
  GenObj_r2_sample_000f99d0_tmp *entry;
  entry = gen_callee_000f99ac(object1);
  return (u8) (entry->f_10);
}
