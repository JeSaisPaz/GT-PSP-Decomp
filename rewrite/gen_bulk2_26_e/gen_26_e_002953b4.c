/* GT PSP EBOOT 0x002953b4 - leaf helper */
#include "gen_bulk2_26_e.h"

void gen_26_e_002953b4(GenObj_26_e_arg0_27c733 *object, GenObj_26_e_arg3_6c0e21 *object2, u32 value3, GenObj_26_e_arg3_6c0e21 *object4)
{
  GenFrame_002953b4 frame;
  s32 offset;
  s32 offset2;
  GenObj_26_e_002953b4_ptr *entry;
  GenFp_002953b4_ptr2 word;
  GenObj_26_e_002953b4_ptr3 *entry2;
  s32 offset3;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object4->f_0);
  GT_STORE_P(frame.f_40 , (void *) object4);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae328);
  }
  offset = GT_LOAD_FN(GenVfn_002953b4_2, GT_LOAD_P(GenVt_002953b4_ptr, entry->f_0)->f_78)(entry);
  if (offset == 0)
  {
    offset = GT_LOAD_FN(GenVfn_002953b4_2, GT_LOAD_P(GenVt_002953b4_object, object->f_0)->f_7c)(object);
    gen_callee_00294c1c(&frame.f_5c, offset + 1);
    if (((void *) object2) != (&frame.f_5c))
    {
      gen_callee_00257ad8(object2, frame.f_5c);
    }
    gen_callee_002579ec(&frame.f_5c);
    if (offset == 0)
    {
      entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
    }
    else
    {
      offset2 = 0;
      entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
      while (1)
      {
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004ae328);
        }
        word = GT_LOAD_FN(GenVfn_002953b4_1, GT_LOAD_P(GenVt_002953b4_ptr, entry->f_0)->f_88);
        GT_LOAD_FN(GenVfn_002953b4_3, GT_LOAD_P(GenVt_002953b4_object, object->f_0)->f_84)(frame.f_60, object, offset2);
        (*word)(entry, offset2, frame.f_60);
        offset2 = offset2 + 1;
        gen_callee_002579ec(frame.f_60);
        if (offset == offset2)
          break;
        entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
      }

      entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
      offset2 = 0;
    }
    else
    {
      (void) offset2;
    }
    GT_LOAD_FN(GenVfn_002953b4_1, GT_LOAD_P(GenVt_002953b4_ptr, entry->f_0)->f_88)(entry, offset, GT_LOAD_P(GenObj_26_e_002953b4_ptr3, frame.f_40));
  }
  else
  {
    offset = GT_LOAD_FN(GenVfn_002953b4_2, GT_LOAD_P(GenVt_002953b4_object, object->f_0)->f_7c)(object);
    entry = (GenObj_26_e_002953b4_ptr *) GT_LOAD_P(GenVt_002953b4_ptr3, GT_LOAD_P(GenObj_26_e_002953b4_ptr3, frame.f_40)->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
      offset2 = 0;
    }
    else
    {
      (void) offset2;
    }
    offset2 = GT_LOAD_FN(GenVfn_002953b4_2, GT_LOAD_P(GenVt_002953b4_ptr, entry->f_0)->f_7c)(entry);
    gen_callee_00294c1c(frame.f_50, offset + offset2);
    if (((void *) object2) != frame.f_50)
    {
      gen_callee_00257ad8(object2, frame.f_50[0]);
    }
    gen_callee_002579ec(frame.f_50);
    offset3 = 0;
    if (offset != 0)
    {
      entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
      while (1)
      {
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004ae328);
        }
        word = GT_LOAD_FN(GenVfn_002953b4_1, GT_LOAD_P(GenVt_002953b4_ptr, entry->f_0)->f_88);
        GT_LOAD_FN(GenVfn_002953b4_3, GT_LOAD_P(GenVt_002953b4_object, object->f_0)->f_84)(frame.f_54, object, offset3);
        (*word)(entry, offset3, frame.f_54);
        offset3 = offset3 + 1;
        gen_callee_002579ec(frame.f_54);
        if (offset == offset3)
          break;
        entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
      }

    }
    if (offset2 != 0)
    {
      entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
      offset3 = 0;
      while (1)
      {
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004ae328);
        }
        entry2 = (GenObj_26_e_002953b4_ptr3 *) GT_LOAD_P(GenVt_002953b4_ptr3, GT_LOAD_P(GenObj_26_e_002953b4_ptr3, frame.f_40)->f_0);
        word = GT_LOAD_FN(GenVfn_002953b4_1, GT_LOAD_P(GenVt_002953b4_ptr, entry->f_0)->f_88);
        if (entry2 == 0)
        {
          gen_callee_00257b7c(gen_str_004ae328);
        }
        GT_LOAD_FN(GenVfn_002953b4_3, GT_LOAD_P(GenVt_002953b4_ptr3, entry2->f_0)->f_84)(frame.f_58, entry2, offset3);
        (*word)(entry, offset3 + offset, frame.f_58);
        gen_callee_002579ec(frame.f_58);
        if (offset2 == (offset3 + 1))
          break;
        entry = GT_LOAD_P(GenObj_26_e_002953b4_ptr, object2->f_0);
        offset3 = offset3 + 1;
      }

    }
  }
  return;
}
