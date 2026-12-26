/* GT PSP EBOOT 0x000898b4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000898b4(GenObj_front_08_arg0_77f2e3 *object, u32 value2, u16 *object3, s32 value4)
{
  GenFrame_000898b4 frame;
  u16 result;
  GenObj_front_08_000898b4_tmp *entry;
  u32 *handle;
  s32 offset;
  if (0 < value4)
  {
    offset = 0;
    result = *object3;
    while (1)
    {
      offset = offset + 1;
      entry = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_front_08_000898b4_tmp, object->f_4), result);
      object3 = ((void *) object3) + 2;
      handle = gen_callee_383d7c_0009017c(GT_LOAD_P(s32, object->f_c));
      if (((entry->f_26 == '\0') && (((*handle) & 2) != 0)) && ((entry = gen_callee_fd4856_000d72c8(GT_LOAD_P(GenObj_front_08_000898b4_tmp, object->f_4), result), entry != 0)))
      {
        (*(u8 *) (void *) &GT_LOAD_P(GenObj_front_08_GenObjNest_000898b4_2, GT_LOAD_P(GenObj_front_08_000898b4_tmp, object->f_4)->f_618)->f_0) = 0;
        frame.f_30[0] = result;
        GT_LOAD_FN(GenVfn_000898b4_1, GT_LOAD_P(GenVt_000898b4_object, object->f_0)->f_70)(object, value2, frame.f_30, 1, 0, 0);
      }
      if (value4 == offset)
        break;
      result = *object3;
    }

  }
  return;
}
