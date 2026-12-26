/* GT PSP EBOOT 0x0031c330 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031c330(GenObj_2c_n_arg0_90d65f *object)
{
  u32 word;
  u8 *handle;
  u32 word2;
  u8 *handle2;
  u32 word3;
  u8 *handle3;
  u32 word4;
  GenObj_2c_n_0031c330_ptr4 *entry;
  GenObj_2c_n_0031c330_ptr5 *entry2;
  GenObj_2c_n_0031c330_ptr6 *entry3;
  entry2 = (void *) gen_arru8ptr_0048f66c;
  object->f_0 = 0xffffffff;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  entry = (void *) object;
  do
  {
    handle = GT_LOAD_P(void, entry2->f_4);
    handle2 = GT_LOAD_P(void, entry2->f_8);
    handle3 = GT_LOAD_P(void, entry2->f_c);
    GT_STORE_P(entry->f_10 , GT_LOAD_P(void, entry2->f_0));
    entry2 = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry2))))))))))))) + 0x10;
    GT_STORE_P(entry->f_14 , handle);
    GT_STORE_P(entry->f_18 , handle2);
    GT_STORE_P(entry->f_1c , handle3);
    entry = (void *) (&entry->f_10);
  }
  while (((void *) entry2) != gen_tbl_0048f76c);
  entry3 = (void *) gen_arru32_0048f56c;
  object->f_110 = 0;
  entry = ((void *) object) + 0x114;
  do
  {
    word2 = entry3->f_4;
    word3 = entry3->f_8;
    word4 = entry3->f_c;
    entry->f_0 = entry3->f_0;
    entry3 = ((void *) entry3) + 0x10;
    entry->f_4 = word2;
    entry->f_8 = word3;
    entry->f_c = word4;
    word2 = gen_data_0048f550;
    entry = (void *) (&entry->f_10);
  }
  while (((void *) entry3) != gen_arru32_0048f66c);
  object->f_214 = gen_data_0048f54c;
  word3 = gen_data_0048f554;
  object->f_218 = word2;
  word2 = gen_data_0048f558;
  object->f_21c = word3;
  word = gen_data_0048f564;
  word4 = gen_data_0048f560;
  word3 = gen_data_0048f55c;
  object->f_220 = word2;
  word2 = gen_data_0048f568;
  object->f_224 = word3;
  object->f_228 = word4;
  object->f_22c = word;
  object->f_230 = word2;
  gen_callee_00332018(&object->f_214, 0, 0x20);
  object->f_234 = 0x14;
  object->f_238 = 5;
  object->f_24c = 0;
  object->f_23c = 0;
  object->f_240 = 0;
  object->f_244 = 0;
  object->f_248 = 0;
  return;
}
