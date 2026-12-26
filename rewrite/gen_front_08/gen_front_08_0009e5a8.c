/* GT PSP EBOOT 0x0009e5a8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009e5a8(GenObj_front_08_arg0_ad51a5 *value, s32 value2, u32 value3_word, GenObj_front_08_arg3_92c1c6 *object4, u32 value5, s32 value6)
{
  u8 value3 = (u8) value3_word;
  s32 state;
  u32 result;
  u32 result2;
  if (value3 == '\0')
  {
    result2 = 0;
    result = 0;
    if (object4 == 0)
      goto label_1;
    state = GT_LOAD_FN(GenVfn_0009e5a8_1, GT_LOAD_P(GenVt_0009e5a8_object4, object4->f_0)->f_60)(object4, value2, 0, 0, value5, value6);
    if (state != 0)
    {
      result2 = 2;
    }
  }
  else
  {
    result = 0;
    result2 = 4;
    if (object4 == 0)
      goto label_1;
  }
  result = gen_callee_435d88_000930d4(((void *) object4) + 0x20);
  label_1:
  gen_callee_321f2e_001499d0(value->f_54, value2, result2, result, value->f_4c + ((*((s16 *) (((void *) GT_LOAD_P(void, value->f_10)) + (value2 * 2)))) * 0x690));

  if ((value->f_18 == '\0') || ((gen_callee_9f1326_0009e4d0(value->f_3c, value2, value5), value6 == 0)))
  {
    return;
  }
  gen_callee_09b136_0009e58c(value->f_3c, value5, value6);
  return;
}
