/* GT PSP EBOOT 0x0035b2b8 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035b2b8(s8 value, GenObj_33_retry_arg1_a483b4 *object2, GenObj_33_retry_arg2_1c91fe *value3, GenObj_33_retry_arg3_206b3a *value4)
{
  s32 *handle;
  s32 *handle2;
  GenObj_33_retry_0035b2b8_ptr3 *entry;
  GenObj_33_retry_0035b2b8_ptr4 *entry2;
  GenObj_33_retry_0035b2b8_ptr5 *entry3;
  entry3 = (void *) (&value4->f_4);
  GT_STORE_P(object2->f_4_ptr1 , (void *) value3);
  object2->f_8 = 0;
  object2->f_c = 0;
  object2->f_0 = 0;
  if (value == '\0')
  {
    GT_STORE_P(value3->f_c_ptr1 , object2);
    handle = (void *) GT_LOAD_P(GenObj_33_retry_0035b2b8_ptr5, value4->f_4);
    if (((void *) value3) == GT_LOAD_P(GenObj_33_retry_arg1_a483b4, value4->f_c))
    {
      GT_STORE_P(value4->f_c_ptr1 , object2);
    }
  }
  else
  {
    GT_STORE_P(value3->f_8_ptr1 , object2);
    if (((void *) value4) == value3)
    {
      GT_STORE_P(value3->f_c_ptr1 , object2);
      GT_STORE_P(value3->f_4_ptr1 , object2);
      handle = (void *) object2;
    }
    else
    {
      handle = (void *) GT_LOAD_P(GenObj_33_retry_0035b2b8_ptr5, value4->f_4);
      if (((void *) value3) == GT_LOAD_P(GenObj_33_retry_arg1_a483b4, value4->f_8))
      {
        GT_STORE_P(value4->f_8_ptr1 , object2);
      }
    }
  }
  label_1:
  if (((void *) object2) == handle)
  {
    label_2:
    *handle = 1;

    return;
  }

  entry = GT_LOAD_P(GenObj_33_retry_0035b2b8_ptr3, object2->f_4);
  entry2 = (void *) object2;
  while (1)
  {
    if (entry->f_0 != 0)
      goto label_2;
    object2 = GT_LOAD_P(GenObj_33_retry_arg1_a483b4, entry->f_4);
    handle2 = (void *) GT_LOAD_P(void, object2->f_8_ptr);
    if (((void *) entry) == handle2)
      break;
    if (handle2 == 0)
    {
      handle = GT_LOAD_P(void, entry->f_8);
    }
    else
    {
      if ((*handle2) == 0)
        goto label_3;
      handle = GT_LOAD_P(void, entry->f_8);
    }
    handle2 = (void *) entry;
    if (((void *) entry2) == handle)
    {
      gen_callee_fd3228_0035b258(entry, entry3);
      handle2 = (void *) GT_LOAD_P(GenObj_33_retry_arg1_a483b4, entry->f_4);
      entry2 = (void *) entry;
    }
    *handle2 = 1;
    object2->f_0 = 0;
    gen_callee_d48f67_0035b1f8(object2, entry3);
    handle = GT_LOAD_P(void, entry3->f_0);
    if (((void *) entry2) == handle)
      goto label_2;
    entry = GT_LOAD_P(GenObj_33_retry_0035b2b8_ptr3, entry2->f_4);
  }

  handle2 = (void *) GT_LOAD_P(void, object2->f_c_ptr);
  if (handle2 == 0)
  {
    handle = GT_LOAD_P(void, entry->f_c);
  }
  else
  {
    if ((*handle2) == 0)
    {
      label_3:
      entry->f_0 = 1;

      *handle2 = 1;
      object2->f_0 = 0;
      goto label_1;
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  handle2 = (void *) entry;
  if (((void *) entry2) == handle)
  {
    gen_callee_d48f67_0035b1f8(entry, entry3);
    handle2 = (void *) GT_LOAD_P(GenObj_33_retry_arg1_a483b4, entry->f_4);
    entry2 = (void *) entry;
  }
  *handle2 = 1;
  object2->f_0 = 0;
  gen_callee_fd3228_0035b258(object2, entry3);
  handle = GT_LOAD_P(void, entry3->f_0);
  object2 = (void *) entry2;
  goto label_1;
}
