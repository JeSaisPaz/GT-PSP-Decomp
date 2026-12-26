/* GT PSP EBOOT 0x0008104c - leaf helper */
#include "gen_sg2_b4.h"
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
extern u8 gen_code_003a20ac[];
extern u8 gen_code_003a20b4[];

void gen_sg2_b4_0008104c(GenObj_sg2_b4_arg0_685815 *value, s32 value2, GenObj_sg2_b4_arg2_9a4dac *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) fvalue10;
  (void) value4;
  (void) value5;
  (void) value6;
  (void) fvalue7;
  (void) fvalue8;
  (void) fvalue9;
  u32 result;
  GenObj_sg2_b4_0008104c_ptr *entry;
  GenObj_sg2_b4_0008104c_tmp2 *entry2;
  GenFp_0008104c_ptr2 word;
  if (value2 == 0)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0008104c_1, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_2c)(entry);
      GT_STORE_P(GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1 , 0);
    }
    if (object3 != 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c);
      result = GT_LOAD_FN(GenVfn_0008104c_5, GT_LOAD_P(GenVt_0008104c_object3, object3->f_0)->f_18)(object3);
      entry2->f_190 = result;
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1);
      if (entry != 0)
      {
        word = GT_LOAD_FN(GenFp_0008104c_ptr2, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(0xb);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1);
        GT_LOAD_FN(GenVfn_0008104c_2, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_c)(entry, gen_str_0049c670, 0x80ff00ff);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1);
        GT_LOAD_FN(GenVfn_0008104c_3, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_14)(entry, value);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1);
        GT_LOAD_FN(GenVfn_0008104c_4, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_003a20ac));
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_190_ptr1);
        label_1:
        GT_LOAD_FN(GenVfn_0008104c_1, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_28)(entry);

        return;
      }
    }
  }
  else
    if (value2 == 1)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)->f_194_ptr1);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0008104c_1, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_2c)(entry);
      *((u32 *) ((GenObj_sg2_b4_GenObjNest_0008104c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)) + 0x194))) = 0;
    }
    if (object3 != 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c);
      result = GT_LOAD_FN(GenVfn_0008104c_5, GT_LOAD_P(GenVt_0008104c_object3, object3->f_0)->f_18)(object3);
      entry2->f_194 = result;
      entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b4_GenObjNest_0008104c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)) + 0x194)))));
      if (entry != 0)
      {
        word = GT_LOAD_FN(GenFp_0008104c_ptr2, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(0x10);
        (*word)(entry, result);
        entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b4_GenObjNest_0008104c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)) + 0x194)))));
        GT_LOAD_FN(GenVfn_0008104c_2, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_c)(entry, gen_str_0049c680, 0xff8080ff);
        entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b4_GenObjNest_0008104c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)) + 0x194)))));
        GT_LOAD_FN(GenVfn_0008104c_3, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_14)(entry, value);
        entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b4_GenObjNest_0008104c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)) + 0x194)))));
        GT_LOAD_FN(GenVfn_0008104c_4, GT_LOAD_P(GenVt_0008104c_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_003a20b4));
        entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b4_GenObjNest_0008104c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0008104c_ptr, value->f_c)) + 0x194)))));
        goto label_1;
      }
    }
  }
  return;
}
