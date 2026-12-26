/* GT PSP EBOOT 0x003340c4 - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_003340c4(GenObj_2c_t_arg0_81f212 *value, s32 value2, u32 value3, GenObj_2c_t_arg3_6a34ac *value4)
{
  GenObj_2c_t_003340c4_ptr *entry;
  GenObj_2c_t_003340c4_tmp *entry2;
  GenObj_2c_t_003340c4_ptr2 *entry3;
  void *handle;
  entry = gen_callee_0035e344(0x10);
  entry2 = GT_LOAD_P(GenObj_2c_t_003340c4_tmp, value4->f_4);
  entry3 = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) GT_LOAD_P(GenObj_2c_t_003340c4_ptr2, value->f_4))))))))))))) + (value2 * 4);
  handle = GT_LOAD_P(GenObj_2c_t_003340c4_ptr, entry3->f_0);
  GT_STORE_P(entry->f_0 , gen_tbl_004d68f8);
  GT_STORE_P(entry->f_4 , entry2);
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  GT_STORE_P(entry->f_0 , gen_tbl_004d68e8);
  entry->f_8 = value3;
  GT_STORE_P(entry->f_c , handle);
  GT_STORE_P(entry3->f_0 , entry);
  return;
}
