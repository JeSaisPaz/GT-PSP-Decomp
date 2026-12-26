/* GT PSP EBOOT 0x00091e74 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00091e74(GenObj_front_08_arg0_0ddd8b *object, s32 value2, s32 value3, s32 value4)
{
  object->f_60 = value2;
  if (value3 == 0)
  {
    object->f_f8 = 0;
  }
  else
  {
    object->f_6c = value3;
    object->f_f8 = 1;
  }
  object->f_68 = value4;
  object->f_a8 = 0;
  object->f_a9 = 0;
  object->f_ec = 0;
  object->f_f0 = 0;
  object->f_f1 = 0;
  object->f_f4 = 0;
  GT_LOAD_FN(GenVfn_00091e74_1, GT_LOAD_P(GenVt_00091e74_object, object->f_0)->f_1c)(object, 1, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  object->f_fc = 0;
  return;
}
