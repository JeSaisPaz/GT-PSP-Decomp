/* GT PSP EBOOT 0x003bb734 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bb734(GenObj_38_e_arg0_18df8d *object, s32 *object2)
{
  GenFrame_003bb734 frame;
  s32 state;
  u32 *handle;
  if (((void *) object) != object2)
  {
    state = object->f_4;
    while (1)
    {
      gen_callee2_003babe4(state, GT_LOAD_P(void, object->f_8), frame.f_2f);
      if (object->f_4 != 0)
      {
        gen_callee3_00331254(object->f_4);
      }
      handle = ((void *) GT_LOAD_P(void, object->f_0)) + (-0xc);
      if ((handle != gen_arru32_00571298) && ((state = gen_callee2_0035c804(((void *) GT_LOAD_P(void, object->f_0)) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_0038f554(handle, &frame.f_30);
      }
      if (object2 == (((void *) object) + 0x14))
        break;
      state = object->f_18;
      object = ((void *) object) + 0x14;
    }

  }
  return;
}
