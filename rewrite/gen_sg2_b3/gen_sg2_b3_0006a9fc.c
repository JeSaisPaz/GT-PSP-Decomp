/* GT PSP EBOOT 0x0006a9fc - leaf helper */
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
extern u8 gen_code_00391638[];

void gen_sg2_b3_0006a9fc(GenObj_sg2_b3_arg0_9f33be *value, s32 value2, GenObj_sg2_b3_arg2_2e94e7 *object3)
{
  GenObj_sg2_b3_0006a9fc_ptr *entry;
  u32 result;
  GenObj_sg2_b3_0006a9fc_tmp2 *entry2;
  GenFp_0006a9fc_ptr2 word;
  gen_callee_5d2507_000668b8(value, value2, object3);
  if (value2 == 0)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70)->f_78_ptr1);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0006a9fc_2, GT_LOAD_P(GenVt_0006a9fc_ptr, entry->f_0)->f_2c)(entry);
      GT_STORE_P(GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70)->f_78_ptr1 , 0);
    }
    if (object3 != 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70);
      result = GT_LOAD_FN(GenVfn_0006a9fc_5, GT_LOAD_P(GenVt_0006a9fc_object3, object3->f_0)->f_18)(object3);
      entry2->f_78 = result;
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70)->f_78_ptr1);
      if (entry != 0)
      {
        word = GT_LOAD_FN(GenFp_0006a9fc_ptr2, GT_LOAD_P(GenVt_0006a9fc_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(0x12);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70)->f_78_ptr1);
        GT_LOAD_FN(GenVfn_0006a9fc_3, GT_LOAD_P(GenVt_0006a9fc_ptr, entry->f_0)->f_14)(entry, value);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70)->f_78_ptr1);
        GT_LOAD_FN(GenVfn_0006a9fc_4, GT_LOAD_P(GenVt_0006a9fc_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_00391638), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x70))));
        GT_LOAD_FN(GenVfn_0006a9fc_1, GT_LOAD_P(GenVt_0006a9fc_obj1, ((GenObj_sg2_b3_0006a9fc_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006a9fc_ptr, value->f_70)->f_78_ptr1))->f_0)->f_28)(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x70)))) + 0x78))));
        return;
      }
    }
  }
  return;
}
