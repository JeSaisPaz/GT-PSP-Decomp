/* GT PSP EBOOT 0x002d265c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d265c(float fvalue, float *object2)
{
  s32 offset;
  GenObj_2c_retry_002d265c_ptr *entry;
  float *handle;
  float *handle2;
  float *handle3;
  float fvalue2;
  handle2 = ((void *) object2) + 144;
  handle3 = ((void *) object2) + 96;
  handle = ((void *) object2) + 128;
  gen_callee_936528_00326abc(handle2, ((void *) object2) + 64);
  gen_callee_044cc0_00326cdc(handle2, handle3);
  gen_callee_044cc0_00326cdc(handle2, handle);
  offset = gen_callee_1338fe_00326868(handle, 0);
  if ((-1) < offset)
  {
    do
    {
      entry = gen_callee_acdd57_00439cc4(((void *) object2) + 8, offset);
      GT_LOAD_FN(GenVfn_002d265c_1, GT_LOAD_P(GenVt_002d265c_ptr, entry->f_0)->f_1c)(entry);
      offset = gen_callee_1338fe_00326868(handle, offset + 1);
    }
    while ((-1) < offset);
  }
  offset = gen_callee_1338fe_00326868(handle2, 0);
  if ((-1) < offset)
  {
    do
    {
      entry = gen_callee_acdd57_00439cc4(((void *) object2) + 8, offset);
      GT_LOAD_FN(GenVfn_002d265c_1, GT_LOAD_P(GenVt_002d265c_ptr, entry->f_0)->f_20)(entry);
      offset = gen_callee_1338fe_00326868(handle2, offset + 1);
    }
    while ((-1) < offset);
  }
  fvalue2 = *object2;
  offset = gen_callee_1338fe_00326868(handle3, 0);
  if ((-1) < offset)
  {
    do
    {
      entry = gen_callee_acdd57_00439cc4(((void *) object2) + 8, offset);
      GT_LOAD_FN(GenVfn_002d265c_2, GT_LOAD_P(GenVt_002d265c_ptr, entry->f_0)->f_18)(GenMulF(fvalue2, fvalue), entry);
      offset = gen_callee_1338fe_00326868(handle3, offset + 1);
    }
    while ((-1) < offset);
  }
  gen_callee_936528_00326abc(((void *) object2) + 64, handle3);
  return;
}
