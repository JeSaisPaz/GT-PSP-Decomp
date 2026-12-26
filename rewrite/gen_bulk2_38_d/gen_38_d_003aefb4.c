/* GT PSP EBOOT 0x003aefb4 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003aefb4(GenObj_38_d_arg0_2bb35e *value)
{
  GenFrame_003aefb4 frame;
  GenObj_38_d_003aefb4_ptr *entry;
  GenObj_38_d_003aefb4_tmp *entry2;
  void *handle;
  GenObj_38_d_003aefb4_tmp3 *entry3;
  GenObj_38_d_003aefb4_ptr2 *entry4;
  u32 *handle2;
  GenObj_38_d_003aefb4_ptr4 *entry5;
  entry5 = (void *) (&value->f_28);
  entry3 = ((void *) value) + 4;
  gen_callee_003ae95c(value->f_c, entry3, gen_code_003adb08);
  gen_callee_003aecfc(value, value->f_8);
  GT_STORE_P(value->f_10 , entry3);
  GT_STORE_P(value->f_c_ptr , (void *) entry3);
  value->f_8 = 0;
  value->f_14 = 0;
  gen_callee_003ae7bc(GT_LOAD_P(void, value->f_18), GT_LOAD_P(void, value->f_1c), gen_code_003adb08);
  gen_callee_003aeb00(&value->f_18, GT_LOAD_P(void, value->f_18), GT_LOAD_P(void, value->f_1c));
  entry4 = GT_LOAD_P(GenObj_38_d_003aefb4_ptr2, value->f_28);
  if (entry4 == 0)
  {
    entry4 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
  }
  else
    if (GT_LOAD_P(GenObj_38_d_003aefb4_tmp3, entry4->f_10) == 0)
  {
    handle2 = (void *) GT_LOAD_P(void, entry4->f_c_ptr);
    entry3 = gen_callee_003adf48();
    frame.f_30[0] = 4;
    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
    if (entry2 == 0)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      label_1:
      entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

      entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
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
    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
    if (entry2 == 0)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      label_2:
      entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

      entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
      GT_STORE_P(entry3->f_34 , entry2);
    }
    else
      if (entry2->f_10 != 0x14)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      goto label_2;
    }
    if (entry4 == 0)
    {
      entry4 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
    }
    else
    {
      entry2->f_1c = entry2->f_1c + (-1);
      entry4->f_0 = entry2->f_c;
      GT_STORE_P(entry2->f_c_ptr , (void *) entry4);
      entry4 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
    }
  }
  else
  {
    entry4 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
  }
  entry5->f_0 = 0;
  if ((entry4 == 0) || ((entry3 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp3, entry4->f_10), GT_STORE_P(entry4->f_10 , ((void *) entry3) + (-1)), (((void *) entry3) + (-1)) != 0)))
  {
    label_3:
    entry4 = (void *) GT_LOAD_P(void, value->f_24_ptr);

  }
  else
  {
    entry5 = (void *) GT_LOAD_P(void, entry4->f_c_ptr);
    entry3 = gen_callee_003adf48();
    frame.f_30[0] = 4;
    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
    if (entry2 == 0)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      label_4:
      entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

      entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
      GT_STORE_P(entry3->f_34 , entry2);
    }
    else
      if (entry2->f_10 != 4)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      goto label_4;
    }
    if (entry5 != 0)
    {
      entry2->f_1c = entry2->f_1c + (-1);
      entry5->f_0 = entry2->f_c;
      GT_STORE_P(entry2->f_c_ptr , (void *) entry5);
    }
    entry4->f_c = 0;
    gen_callee_003adff0(entry4);
    entry3 = gen_callee_003adf48();
    frame.f_30[0] = 0x14;
    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
    if (entry2 == 0)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      label_5:
      entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

      entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
      GT_STORE_P(entry3->f_34 , entry2);
    }
    else
      if (entry2->f_10 != 0x14)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      goto label_5;
    }
    if (entry4 != 0)
    {
      entry2->f_1c = entry2->f_1c + (-1);
      entry4->f_0 = entry2->f_c;
      GT_STORE_P(entry2->f_c_ptr , (void *) entry4);
      goto label_3;
    }
    entry4 = (void *) GT_LOAD_P(void, value->f_24_ptr);
  }
  value->f_24 = 0;
  if ((entry4 == 0) || ((entry3 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp3, entry4->f_10), GT_STORE_P(entry4->f_10 , ((void *) entry3) + (-1)), (((void *) entry3) + (-1)) != 0)))
  {
    label_6:
    entry4 = (void *) GT_LOAD_P(void, value->f_2c_ptr);

  }
  else
  {
    entry5 = (void *) GT_LOAD_P(void, entry4->f_c_ptr);
    entry3 = gen_callee_003adf48();
    frame.f_30[0] = 4;
    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
    if (entry2 == 0)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      label_7:
      entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

      entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
      GT_STORE_P(entry3->f_34 , entry2);
    }
    else
      if (entry2->f_10 != 4)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      goto label_7;
    }
    if (entry5 != 0)
    {
      entry2->f_1c = entry2->f_1c + (-1);
      entry5->f_0 = entry2->f_c;
      GT_STORE_P(entry2->f_c_ptr , (void *) entry5);
    }
    entry4->f_c = 0;
    gen_callee_003adff0(entry4);
    entry3 = gen_callee_003adf48();
    frame.f_30[0] = 0x14;
    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
    if (entry2 == 0)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      label_8:
      entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

      entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
      GT_STORE_P(entry3->f_34 , entry2);
    }
    else
      if (entry2->f_10 != 0x14)
    {
      handle = GT_LOAD_P(void, entry3->f_24);
      goto label_8;
    }
    if (entry4 != 0)
    {
      entry2->f_1c = entry2->f_1c + (-1);
      entry4->f_0 = entry2->f_c;
      GT_STORE_P(entry2->f_c_ptr , (void *) entry4);
      goto label_6;
    }
    entry4 = (void *) GT_LOAD_P(void, value->f_2c_ptr);
  }
  value->f_2c = 0;
  if ((entry4 == 0) || ((entry3 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp3, entry4->f_10), GT_STORE_P(entry4->f_10 , ((void *) entry3) + (-1)), (((void *) entry3) + (-1)) != 0)))
    goto label_9;
  entry5 = (void *) GT_LOAD_P(void, entry4->f_c_ptr);
  entry3 = gen_callee_003adf48();
  frame.f_30[0] = 4;
  entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
  if (entry2 == 0)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
    label_10:
    entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
    GT_STORE_P(entry3->f_34 , entry2);
  }
  else
    if (entry2->f_10 != 4)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
    goto label_10;
  }
  if (entry5 != 0)
  {
    entry2->f_1c = entry2->f_1c + (-1);
    entry5->f_0 = entry2->f_c;
    GT_STORE_P(entry2->f_c_ptr , (void *) entry5);
  }
  entry4->f_c = 0;
  gen_callee_003adff0(entry4);
  entry3 = gen_callee_003adf48();
  frame.f_30[0] = 0x14;
  entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry3->f_34);
  if (entry2 == 0)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
    label_11:
    entry = gen_callee_003add0c(handle, entry3->f_28, frame.f_30, gen_code_003adb40);

    entry2 = GT_LOAD_P(GenObj_38_d_003aefb4_tmp, entry->f_0);
    GT_STORE_P(entry3->f_34 , entry2);
  }
  else
    if (entry2->f_10 != 0x14)
  {
    handle = GT_LOAD_P(void, entry3->f_24);
    goto label_11;
  }
  if (entry4 == 0)
  {
    value->f_30 = 0;
    return;
  }
  entry2->f_1c = entry2->f_1c + (-1);
  entry4->f_0 = entry2->f_c;
  GT_STORE_P(entry2->f_c_ptr , (void *) entry4);
  label_9:
  value->f_30 = 0;

  return;
}
