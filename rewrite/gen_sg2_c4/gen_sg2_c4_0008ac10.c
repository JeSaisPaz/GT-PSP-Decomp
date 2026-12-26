/* GT PSP EBOOT 0x0008ac10 - leaf helper */
#include "gen_sg2_c4.h"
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

void gen_sg2_c4_0008ac10(GenObj_sg2_c4_arg0_86ce6b *object)
{
  GenObj_sg2_c4_0008ac10_ptr *entry;
  GenObj_sg2_c4_0008ac10_ptr2 *entry2;
  s32 offset;
  s32 offset2;
  s32 offset3;
  entry = gen_callee_0c0786_0035e344(0x1d8);
  gen_callee_a3bb82_000d25dc(((void *) entry) + 0x188);
  gen_callee_17df6f_00090444(((void *) entry) + 0x190);
  gen_callee_1e715f_0008ff7c(((void *) entry) + 0x198);
  entry->f_0 = 0;
  gen_callee_65709b_00332018(((void *) entry) + 8, 0, 0x178);
  entry->f_180 = 0;
  offset = 0;
  entry->f_184 = 0;
  entry2 = (void *) entry;
  do
  {
    offset = offset + 1;
    entry2->f_1a0 = 0;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 4);
  offset3 = 0;
  offset = 0x1b0;
  do
  {
    entry2 = (GenObj_sg2_c4_0008ac10_ptr2 *) (((u8 *) entry) + offset);
    offset2 = 0;
    do
    {
      offset2 = offset2 + 1;
      entry2->f_0 = 0;
      entry2 = ((void *) entry2) + 4;
    }
    while (offset2 != 2);
    offset3 = offset3 + 1;
    offset = offset + 8;
  }
  while (offset3 != 4);
  entry->f_1d0 = 0xffffffff;
  entry->f_1d4 = 0;
  GT_STORE_P(object->f_0_ptr1 , entry);
  if ((gen_u8_00571e88 == '\0') && ((offset = gen_callee_0e5a05_0036041c(gen_arrs8_00571e88), offset != 0)))
  {
    GT_STORE_P(gen_ptr_00571e90 , gen_tbl_004bdd18);
    gen_callee_a3228d_00360494(gen_arru8_00571e88);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571e90);
  return;
}
