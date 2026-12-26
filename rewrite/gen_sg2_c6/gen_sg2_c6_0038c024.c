/* GT PSP EBOOT 0x0038c024 - leaf helper */
#include "gen_sg2_c6.h"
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

GenObj_sg2_c6_arg0_e79bb0 *gen_sg2_c6_0038c024(GenObj_sg2_c6_arg0_e79bb0 *object, GenObj_sg2_c6_arg1_f23aa1 *object2)
{
  GenFrame_0038c024 frame;
  void *cursor;
  GenObj_sg2_c6_0038c024_ptr *entry;
  s32 offset;
  GenObj_sg2_c6_0038c024_ptr2 *entry2;
  GenObj_sg2_c6_0038c024_ptr3 *entry3;
  GenObj_sg2_c6_0038c024_tmp3 *entry4;
  GenObj_sg2_c6_0038c024_ptr4 *entry5;
  void *handle;
  u32 offset2;
  if (((void *) object2) != object)
  {
    entry4 = GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, object2->f_4);
    entry2 = GT_LOAD_P(GenObj_sg2_c6_0038c024_ptr2, object2->f_0);
    entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
    handle = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry4)) - ((s32)(__INTPTR_TYPE__) entry2))) >> 4)));
    if (((u32) ((((s32) object->f_8) - ((s32)(__INTPTR_TYPE__) entry)) >> 4)) < ((u32)(__INTPTR_TYPE__) handle))
    {
      cursor = 0;
      offset = 0;
      if (handle != 0)
      {
        cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) << 4);
        offset = gen_callee_314092_00331da0(cursor);
      }
      gen_callee_ecd269_0038bfa8(entry2, entry4, offset, &frame.f_50);
      gen_callee_ca6df8_0038be44(object->f_0, (void *)(__INTPTR_TYPE__) object->f_4, frame.f_4d);
      if (object->f_0 != 0)
      {
        gen_callee_8940b3_00331254(object->f_0);
      }
      GT_STORE_P(object->f_8_ptr2 , offset + cursor);
      object->f_0 = offset;
    }
    else
    {
      offset = object->f_4;
      GT_STORE_P(frame.f_40 , (void *)(__INTPTR_TYPE__) ((offset - ((s32)(__INTPTR_TYPE__) entry)) >> 4));
      if (GT_LOAD_P(void, frame.f_40) < handle)
      {
        if (0 < ((s32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_40)))
        {
          offset2 = 0;
          do
          {
            entry->f_0 = entry2->f_0;
            entry4 = GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry2->f_4);
            entry5 = (void *) (&entry->f_4);
            if (((void *) entry4) != GT_LOAD_P(GenObj_sg2_c6_0038c024_ptr4, entry->f_4))
            {
              if (entry4 != 0)
              {
                entry4->f_4 = entry4->f_4 + 1;
              }
              entry3 = (void *) GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry5->f_0);
              if (entry3 == 0)
              {
                label_1:
                GT_STORE_P(entry5->f_0_ptr1 , entry4);

              }
              else
              {
                offset = entry3->f_4;
                entry3->f_4 = offset + (-1);
                if (offset == 1)
                {
                  GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_8)(entry3);
                  offset = entry3->f_8;
                  entry3->f_8 = offset + (-1);
                  if (offset == 1)
                  {
                    GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_c)(entry3);
                    goto label_1;
                  }
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
                else
                {
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
              }
            }
            entry->f_8 = entry2->f_8;
            entry4 = GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry2->f_c);
            entry5 = (void *) (&entry->f_c);
            if (((void *) entry4) != GT_LOAD_P(GenObj_sg2_c6_0038c024_ptr4, entry->f_c))
            {
              if (entry4 == 0)
              {
                entry3 = (void *) GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry5->f_0);
              }
              else
              {
                entry4->f_4 = entry4->f_4 + 1;
                entry3 = (void *) GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry5->f_0);
              }
              if (entry3 == 0)
              {
                label_2:
                GT_STORE_P(entry5->f_0_ptr1 , entry4);

              }
              else
              {
                offset = entry3->f_4;
                entry3->f_4 = offset + (-1);
                if (offset == 1)
                {
                  GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_8)(entry3);
                  offset = entry3->f_8;
                  entry3->f_8 = offset + (-1);
                  if (offset == 1)
                  {
                    GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_c)(entry3);
                    goto label_2;
                  }
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
                else
                {
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
              }
            }
            offset2 = offset2 + 1;
            entry2 = ((void *) entry2) + 0x10;
            entry = ((void *) entry) + 0x10;
          }
          while (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_40)) != offset2);
          entry2 = GT_LOAD_P(GenObj_sg2_c6_0038c024_ptr2, object2->f_0);
          entry4 = GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, object2->f_4);
          entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
          offset = object->f_4;
        }
        gen_callee_62bf53_0038bfa8(((s32)(__INTPTR_TYPE__) entry2) + ((offset - ((s32)(__INTPTR_TYPE__) entry)) & 0xfffffff0U), entry4, offset, &frame.f_4f);
        cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) << 4);
      }
      else
      {
        if (0 < ((s32)(__INTPTR_TYPE__) handle))
        {
          offset2 = 0;
          do
          {
            entry->f_0 = entry2->f_0;
            entry4 = GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry2->f_4);
            entry5 = (void *) (&entry->f_4);
            if (((void *) entry4) != GT_LOAD_P(GenObj_sg2_c6_0038c024_ptr4, entry->f_4))
            {
              if (entry4 != 0)
              {
                entry4->f_4 = entry4->f_4 + 1;
              }
              entry3 = (void *) GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry5->f_0);
              if (entry3 == 0)
              {
                label_3:
                GT_STORE_P(entry5->f_0_ptr1 , entry4);

              }
              else
              {
                offset = entry3->f_4;
                entry3->f_4 = offset + (-1);
                if (offset == 1)
                {
                  GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_8)(entry3);
                  offset = entry3->f_8;
                  entry3->f_8 = offset + (-1);
                  if (offset == 1)
                  {
                    GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_c)(entry3);
                    goto label_3;
                  }
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
                else
                {
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
              }
            }
            entry->f_8 = entry2->f_8;
            entry4 = GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry2->f_c);
            entry5 = (GenObj_sg2_c6_0038c024_ptr4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 12);
            if (((void *) entry4) != GT_LOAD_P(GenObj_sg2_c6_0038c024_ptr4, entry->f_c))
            {
              if (entry4 == 0)
              {
                entry3 = (void *) GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry5->f_0);
              }
              else
              {
                entry4->f_4 = entry4->f_4 + 1;
                entry3 = (void *) GT_LOAD_P(GenObj_sg2_c6_0038c024_tmp3, entry5->f_0);
              }
              if (entry3 == 0)
              {
                label_4:
                GT_STORE_P(entry5->f_0_ptr1 , entry4);

              }
              else
              {
                offset = entry3->f_4;
                entry3->f_4 = offset + (-1);
                if (offset == 1)
                {
                  GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_8)(entry3);
                  offset = entry3->f_8;
                  entry3->f_8 = offset + (-1);
                  if (offset == 1)
                  {
                    GT_LOAD_FN(GenVfn_0038c024_1, GT_LOAD_P(GenVt_0038c024_ptr3, entry3->f_0)->f_c)(entry3);
                    goto label_4;
                  }
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
                else
                {
                  GT_STORE_P(entry5->f_0_ptr1 , entry4);
                }
              }
            }
            offset2 = offset2 + 1;
            entry2 = (GenObj_sg2_c6_0038c024_ptr2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 16);
            entry = (GenObj_sg2_c6_0038c024_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 16);
          }
          while (((u32)(__INTPTR_TYPE__) handle) != offset2);
          offset = object->f_4;
        }
        gen_callee_d25b86_0038b680(entry, offset, &frame.f_4e);
        cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) << 4);
      }
    }
    GT_STORE_P(object->f_4_ptr2 , (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, object->f_0_ptr)) + ((u32)(__INTPTR_TYPE__) cursor)));
  }
  return object;
}
