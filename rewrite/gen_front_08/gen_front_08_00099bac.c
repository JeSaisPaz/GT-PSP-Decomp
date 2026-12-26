/* GT PSP EBOOT 0x00099bac - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00099bac(GenObj_front_08_arg0_29412e *object, u32 value2, GenObj_front_08_arg2_5cfbbc *object3, u32 value4, u32 value5, float fvalue6)
{
  float fvalue;
  u32 state;
  (void) value2;
  state = ((u32) GT_LOAD_FN(GenVfn_00099bac_1, GT_LOAD_P(GenVt_00099bac_object, object->f_0)->f_20)(object, gt_ptr_from_u32(value2), object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6));
  if (state != 0)
  {
    state = ((u32) GT_LOAD_FN(GenVfn_00099bac_2, GT_LOAD_P(GenVt_00099bac_object3, object3->f_0)->f_30)(object3));
    if (state == 0)
    {
      GT_LOAD_FN(GenVfn_00099bac_3, GT_LOAD_P(GenVt_00099bac_object3, object3->f_0)->f_10)(object3, &object->f_38);
      fvalue = gen_callee_e814bd_0010d290(((void *) object) + 0x30);
      object->f_44 = fvalue;
      return;
    }
  }
  object->f_38 = 0;
  object->f_40 = 0;
  object->f_3c = 0;
  object->f_44 = GenBitsF32((u32) 0);
  return;
}
