/* GT PSP EBOOT 0x0009a258 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_0009a258(GenObj_sg2_b5_arg0_dc63a2 *value, GenObj_sg2_b5_arg1_970c01 *object2)
{
  GenObj_sg2_b5_0009a258_ptr *entry;
  void *cursor;
  GenObj_sg2_b5_0009a258_ptr2 *entry2;
  GenObj_sg2_b5_0009a258_ptr3 *entry3;
  GenObj_sg2_b5_0009a258_ptr4 *entry4;
  GenObj_sg2_b5_0009a258_tmp2 *entry5;
  u32 word;
  entry3 = GT_LOAD_P(GenObj_sg2_b5_0009a258_ptr3, object2->f_4);
  word = object2->f_0;
  if (entry3 != 0)
  {
    GT_STORE_P(entry3->f_4_ptr1 , (void *) (GT_LOAD_P(u8, entry3->f_4) + 1));
  }
  entry5 = GT_LOAD_P(GenObj_sg2_b5_0009a258_tmp2, value->f_24);
  if (entry3 != 0)
  {
    GT_STORE_P(entry3->f_4_ptr1 , (void *) (GT_LOAD_P(u8, entry3->f_4) + 1));
  }
  gen_callee_209f0e_00330888(entry5);
  if (entry5->f_2c == 0)
  {
    gen_callee_677d6f_00099e18(value);
  }
  else
  {
    entry4 = ((void *) entry5) + 0x34;
    if (entry3 != 0)
    {
      GT_STORE_P(entry3->f_4_ptr1 , (void *) (GT_LOAD_P(u8, entry3->f_4) + 1));
    }
    entry = gen_callee_0c0786_0035e344(0x10);
    GT_STORE_P(entry->f_0 , gen_tbl_004be530);
    GT_STORE_P(entry->f_4_ptr1 , value);
    entry->f_8 = word;
    GT_STORE_P(entry->f_c_ptr1 , entry3);
    if (entry3 != 0)
    {
      GT_STORE_P(entry3->f_4_ptr1 , (void *) (GT_LOAD_P(u8, entry3->f_4) + 1));
    }
    if (((void *) GT_LOAD_P(void, entry4->f_0_ptr2)) != entry)
    {
      if (GT_LOAD_P(void, entry5->f_38_ptr2) == 0)
      {
        GT_STORE_P(entry4->f_0_ptr3 , (void *) entry);
      }
      else
      {
        GT_LOAD_FN(GenVfn_0009a258_1, GT_LOAD_P(GenVt_0009a258_obj1, ((GenObj_sg2_b5_0009a258_obj1 *) GT_LOAD_P(void, entry5->f_38_ptr2))->f_0)->f_0)(((GenObj_sg2_b5_0009a258_obj1 *) GT_LOAD_P(void, entry5->f_38_ptr2)), GT_LOAD_P(void, entry4->f_0_ptr2));
        entry5->f_38 = 0;
        entry4->f_0_u32 = 0;
        GT_STORE_P(entry4->f_0_ptr3 , (void *) entry);
      }
      if ((gen_u8_00571f08 == '\0') && ((cursor = gen_callee_156196_0036041c(gen_arrs8_00571f08), cursor != 0)))
      {
        GT_STORE_P(gen_ptr_00571f10 , gen_tbl_004be560);
        gen_callee_a3228d_00360494(gen_arru8_00571f08);
      }
      GT_STORE_P(entry5->f_38_ptr3 , (void *) gen_arru8_00571f10);
    }
    if ((entry3 != 0) && ((cursor = GT_LOAD_P(GenObj_sg2_b5_0009a258_ptr2, entry3->f_4), GT_STORE_P(entry3->f_4_ptr2 , cursor + (-1)), cursor == ((void *) 1))))
    {
      GT_LOAD_FN(GenVfn_0009a258_2, GT_LOAD_P(GenVt_0009a258_ptr3, entry3->f_0)->f_8)(entry3);
      cursor = GT_LOAD_P(GenObj_sg2_b5_0009a258_tmp2, entry3->f_8);
      GT_STORE_P(entry3->f_8_ptr2 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0009a258_2, GT_LOAD_P(GenVt_0009a258_ptr3, entry3->f_0)->f_c)(entry3);
      }
    }
  }
  gen_callee_fc257e_00330b24(entry5);
  entry2 = (void *) (&entry3->f_4);
  if (entry3 != 0)
  {
    entry5 = GT_LOAD_P(GenObj_sg2_b5_0009a258_tmp2, entry2->f_0);
    GT_STORE_P(entry2->f_0_ptr2 , ((void *) entry5) + (-1));
    if (entry5 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0009a258_2, GT_LOAD_P(GenVt_0009a258_ptr3, entry3->f_0)->f_8)(entry3);
      entry5 = GT_LOAD_P(GenObj_sg2_b5_0009a258_tmp2, entry3->f_8);
      GT_STORE_P(entry3->f_8_ptr2 , ((void *) entry5) + (-1));
      if (entry5 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0009a258_2, GT_LOAD_P(GenVt_0009a258_ptr3, entry3->f_0)->f_c)(entry3);
      }
    }
    entry5 = GT_LOAD_P(GenObj_sg2_b5_0009a258_tmp2, entry2->f_0);
    GT_STORE_P(entry2->f_0_ptr2 , ((void *) entry5) + (-1));
    if (entry5 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0009a258_2, GT_LOAD_P(GenVt_0009a258_ptr3, entry3->f_0)->f_8)(entry3);
      entry5 = GT_LOAD_P(GenObj_sg2_b5_0009a258_tmp2, entry3->f_8);
      GT_STORE_P(entry3->f_8_ptr2 , ((void *) entry5) + (-1));
      if (entry5 == ((void *) 1))
      {
        GT_LOAD_FN(GenVfn_0009a258_2, GT_LOAD_P(GenVt_0009a258_ptr3, entry3->f_0)->f_c)(entry3);
        return;
      }
    }
  }
  return;
}
