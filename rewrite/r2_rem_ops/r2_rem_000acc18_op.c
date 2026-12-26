/* GT PSP EBOOT 0x000acc18 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000acc18_op(GenObj_rem_arg0_d1432e *object)
{
  GenFrame_000acc18 frame;
  GenObj_rem_000acc18_tmp *entry;
  u32 result;
  u32 result2;
  GenObj_rem_000acc18_tmp4 *entry2;
  GenObj_rem_000acc18_ptr *entry3;
  GenObj_rem_000acc18_ptr2 *entry4;
  u32 *handle;
  GenObj_rem_000acc18_ptr4 *entry5;
  u32 vres;
  gen_callee_58eec6_003ab680(frame.f_30, object);
  GT_LOAD_FN(GenVfn_000acc18_6, GT_LOAD_P(GenVt_000acc18_object, object->f_0)->f_c)(object, 0);
  if (object->f_4 != 0)
  {
    entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_2c);
    if (object->f_4 == 0xdf)
    {
      entry = gen_callee_9b97c6_000abba4(object);
      GT_STORE_P(object->f_60_ptr1 , entry);
      gen_callee_5b4265_002bc618(object);
      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_60);
      goto label_1;
    }
    goto label_2;
  }
  vres = GT_LOAD_FN(GenVfn_000acc18_1, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_8)(((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38))));
  if (vres == 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
    label_3:
    if (entry != 0)
    {
      entry = 0;
      GT_LOAD_FN(GenVfn_000acc18_2, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_30)((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38), &object->f_48);
      GT_STORE_P(object->f_64 , 0);
      while (entry2 = (void *) GT_LOAD_FN(GenVfn_000acc18_3, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_c)((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38))), ((s32) (__INTPTR_TYPE__) (((void *) entry))) < ((s32) (__INTPTR_TYPE__) (((void *) entry2))))
      {
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
        entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, entry->f_c);
        entry->f_8 = 0;
        handle = (void *) (&entry->f_c);
        if (entry3 != 0)
        {
          entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_4);
          GT_STORE_P(entry3->f_4_ptr3 , ((void *) entry) + (-1));
          if (entry == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_8)(entry3);
            entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_8);
            GT_STORE_P(entry3->f_8_ptr3 , ((void *) entry) + (-1));
            if (entry == ((void *) 1))
            {
              GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_c)(entry3);
              *handle = 0;
            }
            else
            {
              *handle = 0;
            }
          }
          else
          {
            *handle = 0;
          }
        }
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
        entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, entry->f_14);
        entry->f_10 = 0;
        handle = (void *) (&entry->f_14);
        if (entry3 != 0)
        {
          entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_4);
          GT_STORE_P(entry3->f_4_ptr3 , ((void *) entry) + (-1));
          if (entry == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_8)(entry3);
            entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_8);
            GT_STORE_P(entry3->f_8_ptr3 , ((void *) entry) + (-1));
            if (entry == ((void *) 1))
            {
              GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_c)(entry3);
              *handle = 0;
            }
            else
            {
              *handle = 0;
            }
          }
          else
          {
            *handle = 0;
          }
        }
        result2 = GT_LOAD_FN(GenVfn_000acc18_4, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_10)((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38), GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_64));
        gen_callee_b111b3_000acaa0(&frame.f_3c, result2);
        gen_callee_1648c5_003917d8(((void *) object) + 88, &frame.f_3c);
        handle = (void *) (((GenObj_rem_000acc18_tmp *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, frame.f_3c) + (-0xc))));
        if (handle == gen_arru32_00571298)
        {
          entry = (void *) GT_LOAD_P(void, object->f_58_ptr);
        }
        else
        {
          if (gen_callee_fd4175_0035c804(((GenObj_rem_000acc18_tmp *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, frame.f_3c) + (-4))), -1) < 1)
          {
            gen_callee_42d816_0038f554(handle, frame.f_40);
            entry = (void *) GT_LOAD_P(void, object->f_58_ptr);
          }
          else
          {
            entry = (void *) GT_LOAD_P(void, object->f_58_ptr);
          }
        }
        if ((*((s32 *) (((void *) entry) + (-0xc)))) != 0)
        {
          object->f_4 = 0xdf;
          gen_callee_9d822c_002bc764(object, 0, object->f_58, 1, 0, frame.f_30);
          entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_2c);
          goto label_2;
        }
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_60);
        label_1:
        if (entry != ((void *) 2))
        {
          entry2 = (void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
          goto label_4;
        }

        entry = ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_64)) + 1;
        GT_STORE_P(object->f_64_ptr1 , entry);
      }

      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_60);
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
      label_4:
      entry2->f_18 = (entry2->f_18 & 0xfffffffd) | (((u32) (entry != ((void *) 1))) << 1);

      GT_LOAD_FN(GenVfn_000acc18_5, GT_LOAD_P(GenVt_000acc18_obj2, ((GenObj_rem_000acc18_obj2 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48)))->f_0)->f_8)(((GenObj_rem_000acc18_obj2 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48))));
      GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48)->f_18 = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48)->f_18 | 1;
    }

  }
  else
  {
    entry = (void *) GT_LOAD_FN(GenVfn_000acc18_3, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_c)((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)));
    GT_STORE_P(object->f_64_ptr2 , ((void *) entry) + (-1));
    vres = GT_LOAD_FN(GenVfn_000acc18_4, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_10)((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38), ((void *) entry) + (-1));
    if (vres == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
      goto label_3;
    }
    entry5 = ((void *) object) + 84;
    result2 = GT_LOAD_FN(GenVfn_000acc18_1, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_8)(((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38))));
    result = GT_LOAD_FN(GenVfn_000acc18_4, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_10)((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38), GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_64));
    gen_callee_2cd01b_000ac638(&frame.f_38, result2, result);
    entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34);
    object->f_50 = frame.f_38;
    if (GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34) != GT_LOAD_P(void, object->f_54))
    {
      if (GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34) == 0)
      {
        entry4 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
      }
      else
      {
        GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34)->f_4_s32 = GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34)->f_4_s32 + 1;
        entry4 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
      }
      if (entry4 == 0)
      {
        label_5:
        GT_STORE_P(entry5->f_0_ptr , entry3);

      }
      else
      {
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry4->f_4);
        GT_STORE_P(entry4->f_4_ptr1 , ((void *) entry) + (-1));
        if (entry == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr2, entry4->f_0)->f_8)(entry4);
          entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry4->f_8);
          GT_STORE_P(entry4->f_8_ptr1 , ((void *) entry) + (-1));
          if (entry == ((void *) 1))
          {
            GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr2, entry4->f_0)->f_c)(entry4);
            goto label_5;
          }
          GT_STORE_P(entry5->f_0_ptr , entry3);
        }
        else
        {
          GT_STORE_P(entry5->f_0_ptr , GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34));
        }
      }
      entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_34);
    }
    if (entry3 == 0)
    {
      label_6:
      entry = (void *) GT_LOAD_P(void, object->f_50_ptr);

    }
    else
    {
      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_4);
      GT_STORE_P(entry3->f_4_ptr3 , ((void *) entry) + (-1));
      if (entry == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_8)(entry3);
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_8);
        GT_STORE_P(entry3->f_8_ptr3 , ((void *) entry) + (-1));
        if (entry == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_c)(entry3);
          goto label_6;
        }
        entry = (void *) GT_LOAD_P(void, object->f_50_ptr);
      }
      else
      {
        entry = (void *) GT_LOAD_P(void, object->f_50_ptr);
      }
    }
    if (entry == 0)
    {
      label_7:
      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);

    }
    else
    {
      GT_LOAD_FN(GenVfn_000acc18_2, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_30)((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38), ((GenObj_rem_arg0_d1432e *) ((void *) object + 0x50)));
      entry3 = (void *) GT_LOAD_P(void, object->f_4c_ptr);
      GT_STORE_P(object->f_48 , 0);
      object->f_4c = 0;
      if (entry3 == 0)
        goto label_7;
      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_4);
      GT_STORE_P(entry3->f_4_ptr1 , ((void *) entry) + (-1));
      if (entry == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_8)(entry3);
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_8);
        GT_STORE_P(entry3->f_8_ptr1 , ((void *) entry) + (-1));
        if (entry == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_c)(entry3);
          goto label_7;
        }
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
      }
      else
      {
        entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
      }
    }
    if (entry != 0)
    {
      result2 = GT_LOAD_FN(GenVfn_000acc18_1, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_8)(((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38))));
      result = GT_LOAD_FN(GenVfn_000acc18_4, GT_LOAD_P(GenVt_000acc18_obj1, ((GenObj_rem_000acc18_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38)))->f_0)->f_10)((void *) GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_38), GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_64));
      gen_callee_6cfa49_000ac818(result2, result, ((GenObj_rem_arg0_d1432e *) ((void *) object + 0x48)));
      entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, object->f_48);
      goto label_3;
    }
  }
  entry3 = GT_LOAD_P(GenObj_rem_000acc18_ptr, frame.f_2c);
  label_2:
  if ((entry3 != 0) && ((entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_4), GT_STORE_P(entry3->f_4_ptr1 , ((void *) entry) + (-1)), entry == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_8)(entry3);
    entry = GT_LOAD_P(GenObj_rem_000acc18_tmp, entry3->f_8);
    GT_STORE_P(entry3->f_8_ptr1 , ((void *) entry) + (-1));
    if (entry == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_000acc18_7, GT_LOAD_P(GenVt_000acc18_ptr, entry3->f_0)->f_c)(entry3);
    }
  }

  return;
}
