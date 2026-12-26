/* GT PSP EBOOT 0x003444cc - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_003444cc(GenObj_33_b_arg0_7327a1 *object, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_33_b_003444cc_ptr *entry;
  s32 word;
  GenObj_33_b_003444cc_ptr2 *entry2;
  GenObj_33_b_003444cc_ptr3 *entry3;
  GT_LOAD_FN(GenVfn_003444cc_1, GT_LOAD_P(GenVt_003444cc_object, object->f_0)->f_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  entry = GT_LOAD_P(GenObj_33_b_003444cc_ptr, object->f_30);
  if (entry != 0)
  {
    entry2 = GT_LOAD_P(GenObj_33_b_003444cc_ptr2, entry->f_0);
    while (1)
    {
      if ((entry2->f_0 == value2) || (value2 == (-1)))
      {
        GT_LOAD_FN(GenVfn_003444cc_2, GT_LOAD_P(GenVt_003444cc_object, object->f_0)->f_ac)(object, entry2);
        if (entry2->f_40 != 0)
        {
          gen_callee_00328e7c(object->f_28, entry2->f_40);
        }
        gen_callee2_00328e7c(object->f_28, entry2);
        entry3 = GT_LOAD_P(GenObj_33_b_003444cc_ptr3, entry->f_8);
        gen_callee_0031bc48(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x2c, entry);
        gen_callee2_00328e7c(object->f_28, entry);
        if (value2 != (-1))
        {
          (void) word;
          goto label_1;
        }
      }
      else
      {
        entry3 = GT_LOAD_P(GenObj_33_b_003444cc_ptr3, entry->f_8);
      }
      if (entry3 == 0)
        break;
      entry2 = GT_LOAD_P(GenObj_33_b_003444cc_ptr2, entry3->f_0);
      entry = (void *) entry3;
    }

  }
  (void) word;
  label_1:
  GT_LOAD_FN(GenVfn_003444cc_3, GT_LOAD_P(GenVt_003444cc_object, object->f_0)->f_18)(object);

  return;
}
