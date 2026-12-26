/* GT PSP EBOOT 0x00314cec - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_00314cec(GenObj_2c_l_arg0_90e293 *object)
{
  GenObj_2c_l_00314cec_ptr *entry;
  GenObj_2c_l_00314cec_tmp *entry2;
  GenObj_2c_l_00314cec_tmp2 *entry3;
  u32 word;
  entry3 = (void *) GT_LOAD_P(GenObj_2c_l_00314cec_tmp, object->f_c);
  entry = (void *) (((void *) entry3) + 4);
  if (entry3 == 0)
  {
    entry = 0;
  }
  GT_STORE_P(object->f_10 , entry3);
  word = 1;
  entry3 = GT_LOAD_P(GenObj_2c_l_00314cec_tmp2, entry->f_0);
  GT_STORE_P(object->f_c , (void *) entry3);
  if (entry3 == GT_LOAD_P(void, object->f_14))
  {
    entry3 = GT_LOAD_P(GenObj_2c_l_00314cec_tmp2, object->f_0);
    if (entry3 == GT_LOAD_P(GenObj_2c_l_00314cec_tmp2, object->f_8))
    {
      word = 0;
      GT_STORE_P(object->f_8 , 0);
    }
    else
    {
      entry2 = GT_LOAD_P(GenObj_2c_l_00314cec_tmp, entry3->f_30);
      for (; ((void *) GT_LOAD_P(GenObj_2c_l_00314cec_tmp2, object->f_8)) != entry2; entry2 = GT_LOAD_P(GenObj_2c_l_00314cec_tmp, entry2->f_30))
      {
        entry3 = (void *) entry2;
      }

      GT_STORE_P(object->f_8 , entry3);
      word = 1;
      entry2 = GT_LOAD_P(GenObj_2c_l_00314cec_tmp, entry3->f_c);
      GT_STORE_P(object->f_10 , 0);
      GT_STORE_P(object->f_c , entry2);
      entry3 = GT_LOAD_P(GenObj_2c_l_00314cec_tmp2, entry3->f_10);
      GT_STORE_P(object->f_14 , 0);
      GT_STORE_P(object->f_18 , entry3);
    }
  }
  return word;
}
