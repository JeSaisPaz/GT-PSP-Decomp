/* GT PSP EBOOT 0x0007da68 - leaf helper */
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
extern u8 gen_code_003a1190[];
extern u8 gen_code_003a1198[];

void gen_sg2_b4_0007da68(GenObj_sg2_b4_arg0_f0c996 *value, u32 value2, GenObj_sg2_b4_arg2_53835f *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  u32 result;
  GenObj_sg2_b4_0007da68_ptr *entry;
  GenObj_sg2_b4_0007da68_tmp2 *entry2;
  GenFp_0007da68_ptr2 word;
  s32 offset;
  GenObj_sg2_b4_0007da68_ptr3 *entry3;
  offset = value2 * 4;
  entry3 = (void *) (&value->f_c);
  entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b4_GenObjNest_0007da68_1 *) (((u8 *) ((GenObj_sg2_b4_GenObjNest_0007da68_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c)) + offset))) + 0x40)))));
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007da68_1, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_2c)(entry, gt_ptr_from_u32(value2), object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    *((u32 *) ((GenObj_sg2_b4_GenObjNest_0007da68_1 *) (((u8 *) ((GenObj_sg2_b4_GenObjNest_0007da68_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c)) + offset))) + 0x40))) = 0;
  }
  if (object3 != 0)
  {
    if (value2 < 2)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c);
      result = GT_LOAD_FN(GenVfn_0007da68_5, GT_LOAD_P(GenVt_0007da68_object3, object3->f_0)->f_18)(object3);
      *((u32 *) ((u8 *) (((u8 *) (((void *) entry2) + offset)) + 0x40))) = result;
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c);
    }
    else
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c);
    }
    if ((*((s32 *) ((u8 *) (((u8 *) (((void *) entry2) + offset)) + 0x40)))) != 0)
    {
      if (value2 == 0)
      {
        entry = GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, entry2->f_40);
        word = GT_LOAD_FN(GenFp_0007da68_ptr2, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(6);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c)->f_40_ptr1);
        GT_LOAD_FN(GenVfn_0007da68_2, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_c)(entry, gen_str_0049c52c, 0x8000ff00);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c)->f_40_ptr1);
        GT_LOAD_FN(GenVfn_0007da68_3, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_003a1190), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc))));
        entry2 = GT_LOAD_P(GenObj_sg2_b4_0007da68_tmp2, entry3->f_0);
      }
      else
        if (value2 == 1)
      {
        entry = GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, entry2->f_44);
        word = GT_LOAD_FN(GenFp_0007da68_ptr2, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(0xf);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0007da68_ptr, value->f_c)->f_44_ptr1);
        GT_LOAD_FN(GenVfn_0007da68_3, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_003a1198), 0);
        entry2 = GT_LOAD_P(GenObj_sg2_b4_0007da68_tmp2, entry3->f_0);
      }
      else
      {
        entry2 = GT_LOAD_P(GenObj_sg2_b4_0007da68_tmp2, entry3->f_0);
      }
      entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((u8 *) (((u8 *) (((void *) entry2) + offset)) + 0x40)))));
      GT_LOAD_FN(GenVfn_0007da68_4, GT_LOAD_P(GenVt_0007da68_ptr, entry->f_0)->f_14)(entry, value);
      GT_LOAD_FN(GenVfn_0007da68_1, GT_LOAD_P(GenVt_0007da68_obj1, ((GenObj_sg2_b4_0007da68_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((void *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007da68_tmp2, entry3->f_0)) + offset))) + 0x40))))))->f_0)->f_28)((void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((void *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007da68_tmp2, entry3->f_0)) + offset))) + 0x40))))), 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }
  return;
}
