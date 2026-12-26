/* GT PSP EBOOT 0x0009e3ec - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009e3ec(GenObj_front_08_arg0_ae10fa *value, s32 value2)
{
  s32 offset;
  offset = (s32) (*((s16 *) (((void *) GT_LOAD_P(void, value->f_10)) + (value2 * 2))));
  if ((-1) < offset)
  {
    gen_callee_f60a70_0009f978(value->f_8 + (offset * 0x430));
    *((u16 *) (((void *) GT_LOAD_P(void, value->f_10)) + (value2 * 2))) = 0xffff;
    *((u8 *) (((void *) GT_LOAD_P(void, value->f_c)) + offset)) = 0;
    value->f_1c = value->f_1c + (-1);
    gen_callee_134d2a_00128034(((void *) GT_LOAD_P(void, value->f_60)) + (offset * 0x14));
    if (value->f_18 != '\0')
    {
      gen_callee_0411cd_0009e364(value->f_3c, value2);
      return;
    }
  }
  return;
}
