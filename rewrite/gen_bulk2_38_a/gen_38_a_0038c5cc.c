/* GT PSP EBOOT 0x0038c5cc - release a four-stage reference-counted chain */
#include "gen_bulk2_38_a.h"

void gen_38_a_0038c5cc(GenObj_38_a_arg0_9c9f26 *owner)
{
  u8 release_context[16];
  GenObj_38_a_0038c5cc_ptr *ref;
  s32 old_count;

  gen_callee_0038be44(owner->f_20_u32, owner->f_24, release_context);
  if (owner->f_20 == 0)
  {
    ref = GT_LOAD_P(GenObj_38_a_0038c5cc_ptr, owner->f_1c);
  }
  else
  {
    gen_callee_00331254(*((u32 *) (((void *) owner) + 0x20)));
    ref = GT_LOAD_P(GenObj_38_a_0038c5cc_ptr, owner->f_1c);
  }
  if (ref != 0)
  {
    old_count = ref->f_4;
    ref->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_8)(ref);
      old_count = ref->f_8;
      ref->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_c)(ref);
      }
    }
  }

  ref = GT_LOAD_P(GenObj_38_a_0038c5cc_ptr, owner->f_14);
  if (ref != 0)
  {
    old_count = ref->f_4;
    ref->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_8)(ref);
      old_count = ref->f_8;
      ref->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_c)(ref);
      }
    }
  }

  ref = GT_LOAD_P(GenObj_38_a_0038c5cc_ptr, owner->f_c);
  if (ref != 0)
  {
    old_count = ref->f_4;
    ref->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_8)(ref);
      old_count = ref->f_8;
      ref->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_c)(ref);
      }
    }
  }

  ref = GT_LOAD_P(GenObj_38_a_0038c5cc_ptr, owner->f_4);
  if (ref != 0)
  {
    old_count = ref->f_4;
    ref->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_8)(ref);
      old_count = ref->f_8;
      ref->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_0038c5cc_1, GT_LOAD_P(GenVt_0038c5cc_ptr, ref->f_0)->f_c)(ref);
      }
    }
  }
}
