/* GT PSP EBOOT 0x0000734c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0000734c(GenObj_front_arg0_63b299 *object)
{
  GenObj_front_0000734c_ptr *entry;
  GenObj_front_0000734c_ptr2 *entry2;
  s32 offset;
  gen_callee_00167df8(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b63a0);
  GT_STORE_P(object->f_38 , gen_tbl_004b65d8);
  entry = gen_callee_0035e344(0x1c);
  entry->f_0 = 0;
  offset = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry2 = (void *) entry;
  do
  {
    offset = offset + 1;
    entry2->f_c = 0;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 4);
  GT_STORE_P(object->f_e8_ptr1 , entry);
  if ((gen_u8_00570ff8 == '\0') && ((offset = gen_callee_0036041c(gen_arrs8_00570ff8), offset != 0)))
  {
    GT_STORE_P(gen_ptr_00571000 , gen_tbl_004b8bd0);
    gen_callee_00360494(gen_arru8_00570ff8);
  }
  GT_STORE_P(object->f_ec , gen_arru8_00571000);
  return;
}
