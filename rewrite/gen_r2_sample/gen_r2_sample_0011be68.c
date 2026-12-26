/* GT PSP EBOOT 0x0011be68 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_0011be68(GenObj_r2_sample_arg0_9eba0d *object)
{
  GenObj_r2_sample_0011be68_ptr *entry;
  GenObj_r2_sample_0011be68_ptr2 *entry2;
  s32 offset;
  offset = 0;
  GT_STORE_P(object->f_0 , gen_tbl_004c1dc8);
  entry2 = (void *) object;
  do
  {
    entry = (void *) GT_LOAD_P(void, entry2->f_250_ptr);
    offset = offset + 1;
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0011be68_1, GT_LOAD_P(GenVt_0011be68_ptr, entry->f_0)->f_4)(entry);
      entry2->f_250 = 0;
    }
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 0xd);
  gen_callee_00121ff8(object);
  gen_callee_00360654(object);
  return;
}
