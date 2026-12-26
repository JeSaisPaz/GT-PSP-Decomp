/* GT PSP EBOOT 0x0006812c - leaf helper */
#include "gen_sg2_b3.h"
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
extern u8 gen_code_0038faa0[];
extern u8 gen_code_0038faa8[];

void gen_sg2_b3_0006812c(GenObj_sg2_b3_arg0_cd4d76 *value, s32 value2, GenObj_sg2_b3_arg2_c2c112 *object3)
{
  u32 result;
  GenObj_sg2_b3_0006812c_ptr *entry;
  GenObj_sg2_b3_0006812c_tmp2 *entry2;
  GenObj_sg2_b3_0006812c_ptr2 *entry3;
  GenFp_0006812c_ptr3 word;
  s32 offset;
  offset = value2 * 4;
  GT_STORE_P(*((GT_PTR32(s32) *) ((GenObj_sg2_b3_GenObjNest_0006812c_1 *) (((u8 *) ((GenObj_sg2_b3_GenObjNest_0006812c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)) + offset))) + 0x10))), (void *) object3);
  entry2 = GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4);
  entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((u8 *) (((u8 *) (((void *) entry2) + offset)) + 0x1c)))));
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0006812c_1, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_2c)(entry, gt_ptr_from_u32(value2), object3);
    *((u32 *) ((GenObj_sg2_b3_GenObjNest_0006812c_1 *) (((u8 *) ((GenObj_sg2_b3_GenObjNest_0006812c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)) + offset))) + 0x1c))) = 0;
    entry2 = GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4);
  }
  if (object3 == 0)
  {
    entry3 = GT_LOAD_P(GenObj_sg2_b3_0006812c_ptr2, entry2->f_4);
  }
  else
  {
    if (value2 == 0)
    {
      result = GT_LOAD_FN(GenVfn_0006812c_5, GT_LOAD_P(GenVt_0006812c_object3, object3->f_0)->f_18)(object3);
      entry2->f_1c = result;
      entry2 = GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4);
      entry = (void *) GT_LOAD_P(void, entry2->f_1c_ptr);
      if (entry != 0)
      {
        word = GT_LOAD_FN(GenFp_0006812c_ptr3, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(2);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_1c_ptr);
        GT_LOAD_FN(GenVfn_0006812c_3, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_14)(entry, value);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_1c_ptr);
        GT_LOAD_FN(GenVfn_0006812c_4, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_0038faa0), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))));
        GT_LOAD_FN(GenVfn_0006812c_1, GT_LOAD_P(GenVt_0006812c_obj1, ((GenObj_sg2_b3_0006812c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_1c_ptr))->f_0)->f_28)(((GenObj_sg2_b3_0006812c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_1c_ptr)), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4)))) + 0x1c)))) + 0x0))), 0);
        entry2 = GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4);
      }
    }
    else
    {
      if (value2 != 1)
      {
        entry3 = GT_LOAD_P(GenObj_sg2_b3_0006812c_ptr2, entry2->f_4);
        goto label_1;
      }
      result = GT_LOAD_FN(GenVfn_0006812c_5, GT_LOAD_P(GenVt_0006812c_object3, object3->f_0)->f_18)(object3);
      entry2->f_20 = result;
      entry2 = GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4);
      entry = (void *) GT_LOAD_P(void, entry2->f_20_ptr);
      if (entry != 0)
      {
        word = GT_LOAD_FN(GenFp_0006812c_ptr3, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(1);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_20_ptr);
        GT_LOAD_FN(GenVfn_0006812c_3, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_14)(entry, value);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_20_ptr);
        GT_LOAD_FN(GenVfn_0006812c_4, GT_LOAD_P(GenVt_0006812c_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_0038faa8), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))));
        GT_LOAD_FN(GenVfn_0006812c_1, GT_LOAD_P(GenVt_0006812c_obj2, ((GenObj_sg2_b3_0006812c_obj2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_20_ptr))->f_0)->f_28)(((GenObj_sg2_b3_0006812c_obj2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4)->f_20_ptr)), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4)))) + 0x20)))) + 0x0))), 0);
        entry2 = GT_LOAD_P(GenObj_sg2_b3_0006812c_tmp2, value->f_4);
      }
    }
    entry3 = GT_LOAD_P(GenObj_sg2_b3_0006812c_ptr2, entry2->f_4);
  }
  label_1:
  for (; entry3 != 0; entry3 = GT_LOAD_P(GenObj_sg2_b3_0006812c_ptr2, entry3->f_8))
  {
    GT_LOAD_FN(GenVfn_0006812c_2, GT_LOAD_P(GenVt_0006812c_obj3, ((GenObj_sg2_b3_0006812c_obj3 *) ((void *) GT_LOAD_P(void, entry3->f_0)))->f_0)->f_8)((void *) GT_LOAD_P(void, entry3->f_0), value2, object3);
  }


  return;
}
