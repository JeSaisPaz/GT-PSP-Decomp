/* GT PSP EBOOT 0x000944e4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_000944e4(GenObj_front_08_arg0_f1c37c *object, u32 value2, GenObj_front_08_arg2_a858f9 *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_000944e4 frame;
  frame.f_20 = object3->f_3;
  frame.f_15 = object3->f_5;
  frame.f_1c = object3->f_0;
  frame.f_18 = object3->f_6;
  frame.f_17 = object3->f_7;
  frame.f_1d = 0;
  frame.f_19 = 0;
  frame.f_1f = frame.f_20;
  frame.f_1e = frame.f_20;
  frame.f_1b = frame.f_1c;
  frame.f_1a = frame.f_1c;
  frame.f_16 = value4;
  return GT_LOAD_FN(GenVfn_000944e4_1, GT_LOAD_P(GenVt_000944e4_object, object->f_0)->f_14)(object, value2, &frame.f_20, gt_ptr_from_u32(value4_word), gt_ptr_from_u32(*((u8 *) (((void *) object3) + 0x6))), gt_ptr_from_u32(*((u8 *) (((void *) object3) + 0x7))));
}
