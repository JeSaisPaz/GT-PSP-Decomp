/* GT PSP EBOOT 0x0006d3a4 - leaf helper */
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
extern u8 gen_code_00392774[];

void gen_sg2_b3_0006d3a4(GenObj_sg2_b3_arg0_b79e26 *value, s32 value2, GenObj_sg2_b3_arg2_a104e9 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_sg2_b3_0006d3a4_ptr *entry;
  s32 result;
  u32 result2;
  GenObj_sg2_b3_0006d3a4_ptr2 *entry2;
  GenFp_0006d3a4_ptr3 word;
  GenObj_sg2_b3_0006d3a4_ptr4 *entry3;
  if (value2 == 0)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr2, value->f_c);
    entry3 = (void *) (&value->f_c);
    entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0006d3a4_4, GT_LOAD_P(GenVt_0006d3a4_ptr, entry->f_0)->f_2c)(entry, gt_ptr_from_u32(value2), object3, value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9, fvalue10);
      GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr2, value->f_c)->f_0_u32 = 0;
      entry2 = GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr2, value->f_c);
    }
    result = 0;
    if (object3 != 0)
    {
      result = GT_LOAD_FN(GenVfn_0006d3a4_5, GT_LOAD_P(GenVt_0006d3a4_object3, object3->f_0)->f_18)(object3);
    }
    entry2->f_0 = result;
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr, entry3->f_0)->f_0_ptr1);
    if (entry != 0)
    {
      word = GT_LOAD_FN(GenFp_0006d3a4_ptr3, GT_LOAD_P(GenVt_0006d3a4_ptr, entry->f_0)->f_8);
      result2 = gen_callee_898603_00077d94(5);
      (*word)(entry, result2);
      GT_LOAD_FN(GenVfn_0006d3a4_1, GT_LOAD_P(GenVt_0006d3a4_obj1, ((GenObj_sg2_b3_0006d3a4_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr, entry3->f_0)->f_0_ptr1))->f_0)->f_14)(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr, entry3->f_0)->f_0_ptr1), value);
      GT_LOAD_FN(GenVfn_0006d3a4_2, GT_LOAD_P(GenVt_0006d3a4_obj1, ((GenObj_sg2_b3_0006d3a4_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr, entry3->f_0)->f_0_ptr1))->f_0)->f_18)(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr, entry3->f_0)->f_0_ptr1), gt_u32_from_ptr(gen_code_00392774), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc))));
      GT_LOAD_FN(GenVfn_0006d3a4_3, GT_LOAD_P(GenVt_0006d3a4_obj1, ((GenObj_sg2_b3_0006d3a4_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006d3a4_ptr, entry3->f_0)->f_0_ptr1))->f_0)->f_28)(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc)))) + 0x0))));
      return;
    }
  }
  return;
}
