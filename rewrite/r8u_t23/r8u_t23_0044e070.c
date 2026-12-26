/* GT PSP EBOOT 0x0044e070 - leaf helper */
#include "r8u_t23.h"

GenObj_t23_arg0_4c5cdd *r8u_t23_0044e070(GenObj_t23_arg0_4c5cdd *object, GenObj_t23_arg1_1b0b79 *object2)
{
  GenObj_t23_0044e070_tmp *entry;
  u32 result;
  u8 *handle;
  s32 offset;
  u8 *handle2;
  s32 cursor;
  s32 length;
  GenObj_t23_0044e070_ptr3 *entry2;
  GenObj_t23_0044e070_ptr4 *entry3;
  if (((void *) object) != object2)
  {
    entry3 = GT_LOAD_P(GenObj_t23_0044e070_ptr4, object->f_0);
    entry2 = GT_LOAD_P(GenObj_t23_0044e070_ptr3, object2->f_0);
    if ((((void *) entry3) == object) || (((void *) entry2) == object2))
    {
      label_1:
      if (((void *) object2) != entry2)
      {
        do
        {
          entry = (GenObj_t23_0044e070_tmp *) gen_callee_00331da0(0x1c);
          if (r8u_ptr_word(entry) != 0xfffffff8u)
          {
            cursor = entry2->f_8;
            offset = entry2->f_c;
            GT_STORE_P(entry->f_10 , GT_LOAD_P(GenObj_t23_0044e070_tmp, entry2->f_10));
            entry->f_c = offset;
            entry->f_8 = (s8) cursor;
            entry->f_18 = 0;
            cursor = entry2->f_18;
            entry->f_14 = 0;
            entry->f_18 = cursor;
            if (0 < cursor)
            {
              result = gen_callee_0036061c(gt_ptr_from_u32((u32) cursor));
              entry->f_14 = result;
              if (0 < entry->f_18)
              {
                offset = 0;
                cursor = (s32) r8u_ptr_word(GT_LOAD_P(void, entry2->f_14));
                while (1)
                {
                  handle = r8u_word_ptr((u32) cursor) + offset;
                  handle2 = (u8 *) GT_LOAD_P(void, entry->f_14_ptr) + offset;
                  offset = offset + 1;
                  *handle2 = *handle;
                  if (entry->f_18 <= offset)
                    break;
                  cursor = (s32) r8u_ptr_word(GT_LOAD_P(void, entry2->f_14));
                }

              }
            }
          }
          gen_callee_00358078(entry, object);
          entry2 = GT_LOAD_P(GenObj_t23_0044e070_ptr3, entry2->f_0);
        }
        while (((void *) object2) != entry2);
        return object;
      }

    }
    else
    {
      do
      {
        if (((void *) (&entry3->f_8)) == (&entry2->f_8))
        {
          entry3 = GT_LOAD_P(GenObj_t23_0044e070_ptr4, entry3->f_0);
        }
        else
        {
          entry = GT_LOAD_P(GenObj_t23_0044e070_tmp, entry2->f_10);
          cursor = entry2->f_c;
          entry3->f_8 = (s8) entry2->f_8;
          entry3->f_c = cursor;
          GT_STORE_P(entry3->f_10 , entry);
          if ((void *) (&entry3->f_14) != (void *) (&entry2->f_14))
          {
            if (GT_LOAD_P(void, entry3->f_14) == 0)
            {
              length = entry2->f_18;
            }
            else
            {
              gen_callee2_00360654(gt_u32_from_ptr(GT_LOAD_P(void, entry3->f_14)));
              length = entry2->f_18;
            }
            GT_STORE_P(entry3->f_14 , 0);
            entry3->f_18 = length;
            if (0 < length)
            {
              entry = gen_callee2_0036061c(gt_ptr_from_u32((u32) length));
              GT_STORE_P(entry3->f_14 , entry);
              if (0 < entry3->f_18)
              {
                cursor = 0;
                while (1)
                {
                  handle = (u8 *) GT_LOAD_P(void, entry2->f_14) + cursor;
                  handle2 = (u8 *) GT_LOAD_P(void, entry3->f_14) + cursor;
                  cursor = cursor + 1;
                  *handle2 = *handle;
                  if (entry3->f_18 <= cursor)
                    break;
                }

              }
            }
          }
          entry3 = GT_LOAD_P(GenObj_t23_0044e070_ptr4, entry3->f_0);
        }
        entry2 = GT_LOAD_P(GenObj_t23_0044e070_ptr3, entry2->f_0);
        if (((void *) object) == entry3)
          goto label_1;
      }
      while (((void *) entry2) != object2);
    }
    if (((void *) object) != entry3)
    {
      do
      {
        entry3 = gen_callee_0044e01c(object, entry3);
      }
      while (((void *) object) != entry3);
    }
  }
  return object;
}
