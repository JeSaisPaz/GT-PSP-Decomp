/* GT PSP EBOOT 0x003ae660 - leaf helper */
#include "gen_bulk2_38_d.h"

GenObj_38_d_arg1_451b24 *gen_38_d_003ae660(GenObj_38_d_arg1_451b24 *object, GenObj_38_d_arg1_451b24 *object2)
{
  GenFrame_003ae660 frame;
  GenObj_38_d_003ae660_ptr *entry;
  GenObj_38_d_003ae660_tmp *entry2;
  void *handle;
  GenObj_38_d_003ae660_tmp3 *entry3;
  GenObj_38_d_003ae660_ptr2 *entry4;
  u32 *handle2;
  entry3 = GT_LOAD_P(GenObj_38_d_003ae660_tmp3, object2->f_0);
  if (entry3 != 0)
  {
    entry3->f_10 = entry3->f_10 + 1;
  }
  entry4 = (void *) GT_LOAD_P(GenObj_38_d_003ae660_tmp3, object->f_0);
  GT_STORE_P(object->f_0 , entry3);
  if (entry4 == 0)
  {
    return object;
  }
  entry3 = GT_LOAD_P(GenObj_38_d_003ae660_tmp3, entry4->f_10);
  GT_STORE_P(entry4->f_10 , ((void *) entry3) + (-1));
  if ((((void *) entry3) + (-1)) != 0)
  {
    return object;
  }
  handle2 = (void *) GT_LOAD_P(void, entry4->f_c_ptr);
  entry3 = gen_callee_003adf48();
  frame.f_30[0] = 4;
  entry2 = GT_LOAD_P(GenObj_38_d_003ae660_tmp, entry3->f_34);
  if (entry2 == 0)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
    label_1:
    entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

    entry2 = GT_LOAD_P(GenObj_38_d_003ae660_tmp, entry->f_0);
    GT_STORE_P(entry3->f_34 , entry2);
  }
  else
    if (entry2->f_10 != 4)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
    goto label_1;
  }
  if (handle2 != 0)
  {
    entry2->f_1c = entry2->f_1c + (-1);
    *handle2 = entry2->f_c;
    GT_STORE_P(entry2->f_c_ptr , (void *) handle2);
  }
  entry4->f_c = 0;
  gen_callee_003adff0(entry4);
  entry3 = gen_callee_003adf48();
  frame.f_30[0] = 0x14;
  entry2 = GT_LOAD_P(GenObj_38_d_003ae660_tmp, entry3->f_34);
  if (entry2 == 0)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
  }
  else
  {
    if (entry2->f_10 == 0x14)
      goto label_2;
    handle = GT_LOAD_P(void, entry3->f_24);
  }
  entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);
  entry2 = GT_LOAD_P(GenObj_38_d_003ae660_tmp, entry->f_0);
  GT_STORE_P(entry3->f_34 , entry2);
  label_2:
  if (entry4 != 0)
  {
    entry2->f_1c = entry2->f_1c + (-1);
    entry4->f_0 = entry2->f_c;
    GT_STORE_P(entry2->f_c_ptr , (void *) entry4);
  }

  return object;
}
