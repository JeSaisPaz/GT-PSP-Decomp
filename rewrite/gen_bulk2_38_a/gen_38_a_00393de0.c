/* GT PSP EBOOT 0x00393de0 - assign payload data into a two-slot reference-counted field */
#include "gen_bulk2_38_a.h"

void gen_38_a_00393de0(GenObj_38_a_arg0_3c3f2c *object, GenObj_38_a_arg1_545c3a *input, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_38_a_00393de0_ptr *new_ref;
  GenObj_38_a_00393de0_ptr *previous_ref;
  GenObj_38_a_arg0_3c3f2c *slot = object;
  u32 payload_value;
  s32 old_count;

  new_ref = GT_LOAD_P(GenObj_38_a_00393de0_ptr, input->f_4);
  payload_value = input->f_0;
  slot = (void *)((u8 *)object + ((s32) ((1 - (u32)object->f_25) * 8)));
  if (new_ref != 0)
  {
    new_ref->f_4 = new_ref->f_4 + 1;
  }
  slot->f_14 = payload_value;
  if (new_ref == GT_LOAD_P(GenObj_38_a_00393de0_ptr, slot->f_18))
  {
    goto update_new_ref;
  }
  if (new_ref == 0)
  {
    previous_ref = GT_LOAD_P(GenObj_38_a_00393de0_ptr, slot->f_18);
  }
  else
  {
    new_ref->f_4 = new_ref->f_4 + 1;
    previous_ref = GT_LOAD_P(GenObj_38_a_00393de0_ptr, slot->f_18);
  }
  if (previous_ref != 0)
  {
    old_count = previous_ref->f_4;
    previous_ref->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_00393de0_1, GT_LOAD_P(GenVt_00393de0_ptr, previous_ref->f_0)->f_8)(previous_ref, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      old_count = previous_ref->f_8;
      previous_ref->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_00393de0_1, GT_LOAD_P(GenVt_00393de0_ptr, previous_ref->f_0)->f_c)(previous_ref, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  GT_STORE_P(slot->f_18 , new_ref);

update_new_ref:
  if (new_ref != 0)
  {
    old_count = new_ref->f_4;
    new_ref->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_00393de0_1, GT_LOAD_P(GenVt_00393de0_ptr, new_ref->f_0)->f_8)(new_ref, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      old_count = new_ref->f_8;
      new_ref->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_00393de0_1, GT_LOAD_P(GenVt_00393de0_ptr, new_ref->f_0)->f_c)(new_ref, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
}
