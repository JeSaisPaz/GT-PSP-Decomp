/* GT PSP EBOOT 0x0009daf4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009daf4(GenObj_front_08_arg0_62f60c *object, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  u32 result;
  s32 state;
  GenObj_front_08_0009daf4_ptr *entry;
  state = (s32) (*((s16 *) (((void *) GT_LOAD_P(void, object->f_10)) + (value2 * 2))));
  if (state != (-1))
  {
    entry = ((void *) GT_LOAD_P(GenObj_front_08_0009daf4_ptr, object->f_8)) + (state * 0x430);
    state = GT_LOAD_FN(GenVfn_0009daf4_1, GT_LOAD_P(GenVt_0009daf4_ptr, entry->f_0)->f_7c)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
    if (state != 0)
    {
      GT_LOAD_FN(GenVfn_0009daf4_2, GT_LOAD_P(GenVt_0009daf4_object, object->f_0)->f_28)(object, value2);
    }
    gen_callee_b6ebb1_001491ec(gt_ptr_from_u32(object->f_54), value2);
    gen_callee_e65ddd_0014924c(object->f_54, value2);
    result = gen_callee_53b526_00148ff8(object->f_54, value2);
    GT_LOAD_FN(GenVfn_0009daf4_2, GT_LOAD_P(GenVt_0009daf4_ptr, entry->f_0)->f_e0)(entry, result);
    entry->f_26c = object->f_48;
  }
  return;
}
