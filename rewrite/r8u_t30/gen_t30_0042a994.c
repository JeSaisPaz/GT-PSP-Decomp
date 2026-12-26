/* GT PSP EBOOT 0x0042a994 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 *gen_t30_0042a994(u32 *object, u32 *object2, u32 value3, GenObj_t30_arg3_b0e186 *object4)
{
  GenFrame_0042a994 frame;
  s32 state;
  while (1)
  {
    while (state = GT_LOAD_FN(GenVfn_0042a994_1, GT_LOAD_P(GenVt_0042a994_object4, object4->f_0)->f_8)(object4, r8u_word(object), value3), state != 0)
    {
      object = ((void *) object) + 4;
    }

    (void) state;
    while (1)
    {
      object2 = ((void *) object2) + (-4);
      state = GT_LOAD_FN(GenVfn_0042a994_1, GT_LOAD_P(GenVt_0042a994_object4, object4->f_0)->f_8)(object4, value3, r8u_word(object2));
      if (state == 0)
        break;
      (void) state;
    }

    if (object2 <= object)
      break;
    gen_callee_00272abc((void *) frame.f_30, (void *) object);
    if (object2 != object)
    {
      gen_callee_00257ad8(object, *object2);
    }
    if (object2 != frame.f_30)
    {
      gen_callee_00257ad8(object2, (s32) frame.f_30[0]);
    }
    gen_callee3_002579ec(frame.f_30);
    object = ((void *) object) + 4;
  }

  return object;
}
