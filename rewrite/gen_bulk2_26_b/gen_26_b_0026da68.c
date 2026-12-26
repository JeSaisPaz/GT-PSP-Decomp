/* GT PSP EBOOT 0x0026da68 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026da68(GenObj_26_b_arg0_9a1417 *object)
{
  GenFrame_0026da68 frame;
  s32 state;
  u32 word;
  word = 0xffffffff;
  if (object->f_14 == 0)
  {
    frame.f_20[0] = 0;
    state = GT_LOAD_FN(GenVfn_0026da68_1, GT_LOAD_P(GenVt_0026da68_object, object->f_0)->f_110)(object, frame.f_20, 1);
    word = 0xffffffff;
    if (state == 1)
    {
      word = (u32) frame.f_20[0];
    }
  }
  return word;
}
