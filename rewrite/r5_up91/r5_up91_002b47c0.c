/* GT PSP EBOOT 0x002b47c0 - leaf helper */
#include "r5_up91.h"
#include "../include/gt_fpu.h"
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

void r5_up91_002b47c0(float value_f, GenObj_up91_arg1_624806 *object2, u8 value3)
{
  u32 value = gt_fpu_bits(value_f);
  GenObj_up91_002b47c0_tmp *entry;
  entry = GT_LOAD_P(GenObj_up91_002b47c0_tmp, object2->f_0);
  entry->f_27a = value3;
  entry->f_268 = value;
  return;
}
