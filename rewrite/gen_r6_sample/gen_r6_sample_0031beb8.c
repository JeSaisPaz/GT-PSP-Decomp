/* GT PSP EBOOT 0x0031beb8 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_0031beb8(GenObj_r6_sample_arg0_76f72a *object)
{
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_r6_sample_0031beb8_ptr2 *entry;
  GenObj_r6_sample_0031beb8_ptr2 *entry2;
  entry2 = (void *) gen_arru32_0048f44c;
  GT_STORE_P(object->f_0 , gen_tbl_004ca030);
  object->f_4 = 0xffffffff;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  entry = ((void *) object) + 0x14;
  do
  {
    word = entry2->f_4;
    word2 = entry2->f_8;
    word3 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    entry2 = ((void *) entry2) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    entry = ((void *) entry) + 0x10;
  }
  while (((void *) entry2) != gen_arru32_0048f54c);
  entry2 = (void *) gen_arru32_0048f34c;
  object->f_114 = 0;
  entry = ((void *) object) + 0x118;
  do
  {
    word = entry2->f_4;
    word2 = entry2->f_8;
    word3 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    entry2 = ((void *) entry2) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    entry = ((void *) entry) + 0x10;
  }
  while (((void *) entry2) != gen_arru32_0048f44c);
  object->f_218 = 0;
  return;
}
