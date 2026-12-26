/* GT PSP EBOOT 0x003ae340 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003ae340(GenObj_38_d_arg0_93ce01 *object, u32 *object2)
{
  GenFrame_003ae340 frame;
  GenObj_38_d_003ae340_tmp *entry;
  GenObj_38_d_003ae340_ptr *entry2;
  GenObj_38_d_003ae340_tmp2 *entry3;
  void *handle;
  GenObj_38_d_003ae340_ptr2 *entry4;
  u32 *handle2;
  if (((void *) object) == object2)
  {
    return;
  }
  entry4 = GT_LOAD_P(GenObj_38_d_003ae340_ptr2, object->f_0);
  do
  {
    if ((entry4 != 0) && ((entry = GT_LOAD_P(GenObj_38_d_003ae340_tmp, entry4->f_10), GT_STORE_P(entry4->f_10 , ((void *) entry) + (-1)), (((void *) entry) + (-1)) == 0)))
    {
      handle2 = (void *) GT_LOAD_P(void, entry4->f_c_ptr);
      entry = gen_callee_003adf48();
      frame.f_30[0] = 4;
      entry3 = GT_LOAD_P(GenObj_38_d_003ae340_tmp2, entry->f_34);
      if (entry3 == 0)
      {
        handle = GT_LOAD_P(void, entry->f_24);
        label_1:
        entry2 = gen_callee_003add0c(handle, entry->f_28, frame.f_30, gen_code_003adb40);

        entry3 = GT_LOAD_P(GenObj_38_d_003ae340_tmp2, entry2->f_0);
        GT_STORE_P(entry->f_34 , entry3);
      }
      else
        if (entry3->f_10 != 4)
      {
        handle = GT_LOAD_P(void, entry->f_24);
        goto label_1;
      }
      if (handle2 != 0)
      {
        entry3->f_1c = entry3->f_1c + (-1);
        *handle2 = entry3->f_c;
        GT_STORE_P(entry3->f_c_ptr , (void *) handle2);
      }
      entry4->f_c = 0;
      gen_callee_003adff0(entry4);
      entry = gen_callee_003adf48();
      frame.f_30[0] = 0x14;
      entry3 = GT_LOAD_P(GenObj_38_d_003ae340_tmp2, entry->f_34);
      if (entry3 == 0)
      {
        handle = GT_LOAD_P(void, entry->f_24);
        label_2:
        entry2 = gen_callee_003add0c(handle, entry->f_28, frame.f_30, gen_code_003adb40);

        entry3 = GT_LOAD_P(GenObj_38_d_003ae340_tmp2, entry2->f_0);
        GT_STORE_P(entry->f_34 , entry3);
      }
      else
        if (entry3->f_10 != 0x14)
      {
        handle = GT_LOAD_P(void, entry->f_24);
        goto label_2;
      }
      if (entry4 != 0)
      {
        entry3->f_1c = entry3->f_1c + (-1);
        entry4->f_0 = entry3->f_c;
        GT_STORE_P(entry3->f_c_ptr , (void *) entry4);
      }
    }
    object = ((void *) object) + 4;
    if (((void *) object2) == object)
    {
      return;
    }
    entry4 = GT_LOAD_P(GenObj_38_d_003ae340_ptr2, object->f_0);
  }
  while (1);
}
