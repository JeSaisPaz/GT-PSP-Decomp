/* GT PSP EBOOT 0x0006e1dc - leaf helper */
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
extern u8 gen_code_00392e54[];
extern u8 gen_code_00392e5c[];

void gen_sg2_b3_0006e1dc(GenObj_sg2_b3_arg0_46f741 *value, s32 value2, GenObj_sg2_b3_arg2_f92927 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  u32 result;
  GenObj_sg2_b3_0006e1dc_ptr *entry;
  GenObj_sg2_b3_0006e1dc_ptr2 *entry2;
  GenFp_0006e1dc_ptr3 word;
  GenObj_sg2_b3_0006e1dc_ptr4 *entry3;
  if (value2 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr2, value->f_5c);
    entry3 = (void *) (&value->f_5c);
    if (((void *) GT_LOAD_P(void, entry2->f_0_ptr)) == 0)
    {
      entry = (void *) GT_LOAD_P(void, entry2->f_4_ptr);
    }
    else
    {
      GT_LOAD_FN(GenVfn_0006e1dc_1, GT_LOAD_P(GenVt_0006e1dc_obj1, ((GenObj_sg2_b3_0006e1dc_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_0_ptr)))->f_0)->f_2c)(((GenObj_sg2_b3_0006e1dc_obj1 *) ((void *) GT_LOAD_P(void, entry2->f_0_ptr))), gt_ptr_from_u32(value2), object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr2, value->f_5c)->f_0 = 0;
      entry2 = GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr2, value->f_5c);
      entry = (void *) GT_LOAD_P(void, entry2->f_4_ptr);
    }
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0006e1dc_1, GT_LOAD_P(GenVt_0006e1dc_ptr, entry->f_0)->f_2c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr2, value->f_5c)->f_4 = 0;
      entry2 = GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr2, value->f_5c);
    }
    result = 0;
    if (object3 != 0)
    {
      result = GT_LOAD_FN(GenVfn_0006e1dc_4, GT_LOAD_P(GenVt_0006e1dc_object3, object3->f_0)->f_18)(object3);
    }
    entry2->f_0 = result;
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0);
    entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
    if (entry != 0)
    {
      word = GT_LOAD_FN(GenFp_0006e1dc_ptr3, GT_LOAD_P(GenVt_0006e1dc_ptr, entry->f_0)->f_8);
      result = gen_callee_898603_00077d94(3);
      (*word)(entry, result);
      GT_LOAD_FN(GenVfn_0006e1dc_2, GT_LOAD_P(GenVt_0006e1dc_obj2, ((GenObj_sg2_b3_0006e1dc_obj2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_0_ptr1))->f_0)->f_14)(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_0_ptr1), value);
      GT_LOAD_FN(GenVfn_0006e1dc_3, GT_LOAD_P(GenVt_0006e1dc_obj2, ((GenObj_sg2_b3_0006e1dc_obj2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_0_ptr1))->f_0)->f_18)(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_0_ptr1), gt_u32_from_ptr(gen_code_00392e54), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x5c))));
      GT_LOAD_FN(GenVfn_0006e1dc_1, GT_LOAD_P(GenVt_0006e1dc_obj2, ((GenObj_sg2_b3_0006e1dc_obj2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_0_ptr1))->f_0)->f_28)(((GenObj_sg2_b3_0006e1dc_obj2 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_0_ptr1)), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x5c)))) + 0x0)))) + 0x0))), 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0);
    }
    result = 0;
    if (object3 != 0)
    {
      result = GT_LOAD_FN(GenVfn_0006e1dc_4, GT_LOAD_P(GenVt_0006e1dc_object3, object3->f_0)->f_18)(object3);
    }
    entry2->f_4 = result;
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_4_ptr1);
    if (entry != 0)
    {
      word = GT_LOAD_FN(GenFp_0006e1dc_ptr3, GT_LOAD_P(GenVt_0006e1dc_ptr, entry->f_0)->f_8);
      result = gen_callee_898603_00077d94(4);
      (*word)(entry, result);
      GT_LOAD_FN(GenVfn_0006e1dc_2, GT_LOAD_P(GenVt_0006e1dc_obj3, ((GenObj_sg2_b3_0006e1dc_obj3 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_4_ptr1))->f_0)->f_14)(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_4_ptr1), value);
      GT_LOAD_FN(GenVfn_0006e1dc_3, GT_LOAD_P(GenVt_0006e1dc_obj3, ((GenObj_sg2_b3_0006e1dc_obj3 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_4_ptr1))->f_0)->f_18)(GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GenObj_sg2_b3_GenObjNest_0006e1dc_2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)) + 4)))), gt_u32_from_ptr(gen_code_00392e5c), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x5c))));
      GT_LOAD_FN(GenVfn_0006e1dc_1, GT_LOAD_P(GenVt_0006e1dc_obj3, ((GenObj_sg2_b3_0006e1dc_obj3 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_4_ptr1))->f_0)->f_28)(((GenObj_sg2_b3_0006e1dc_obj3 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006e1dc_ptr, entry3->f_0)->f_4_ptr1)), 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }
  return;
}
