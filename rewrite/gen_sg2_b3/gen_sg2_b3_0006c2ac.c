/* GT PSP EBOOT 0x0006c2ac - leaf helper */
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
extern u8 gen_code_003924c4[];

void gen_sg2_b3_0006c2ac(GenObj_sg2_b3_arg0_ea2d69 *value, s32 value2, GenObj_sg2_b3_arg2_9ab68c *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_sg2_b3_0006c2ac_ptr *entry;
  u32 result;
  GenObj_sg2_b3_0006c2ac_tmp2 *entry2;
  GenFp_0006c2ac_ptr2 word;
  if (value2 == 0)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c)->f_80_ptr1);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0006c2ac_2, GT_LOAD_P(GenVt_0006c2ac_ptr, entry->f_0)->f_2c)(entry, gt_ptr_from_u32(value2), object3, value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9, fvalue10);
      GT_STORE_P(GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c)->f_80_ptr1 , 0);
    }
    if (object3 != 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c);
      result = GT_LOAD_FN(GenVfn_0006c2ac_5, GT_LOAD_P(GenVt_0006c2ac_object3, object3->f_0)->f_18)(object3);
      entry2->f_80 = result;
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c)->f_80_ptr1);
      if (entry != 0)
      {
        word = GT_LOAD_FN(GenFp_0006c2ac_ptr2, GT_LOAD_P(GenVt_0006c2ac_ptr, entry->f_0)->f_8);
        result = gen_callee_898603_00077d94(0xd);
        (*word)(entry, result);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c)->f_80_ptr1);
        GT_LOAD_FN(GenVfn_0006c2ac_3, GT_LOAD_P(GenVt_0006c2ac_ptr, entry->f_0)->f_14)(entry, value);
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c)->f_80_ptr1);
        GT_LOAD_FN(GenVfn_0006c2ac_4, GT_LOAD_P(GenVt_0006c2ac_ptr, entry->f_0)->f_18)(entry, gt_u32_from_ptr(gen_code_003924c4), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc))));
        GT_LOAD_FN(GenVfn_0006c2ac_1, GT_LOAD_P(GenVt_0006c2ac_obj1, ((GenObj_sg2_b3_0006c2ac_obj1 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0006c2ac_ptr, value->f_c)->f_80_ptr1))->f_0)->f_28)(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc)))) + 0x80))));
        return;
      }
    }
  }
  return;
}
