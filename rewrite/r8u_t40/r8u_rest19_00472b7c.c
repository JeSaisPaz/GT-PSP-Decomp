/* GT PSP EBOOT 0x00472b7c - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r8u_rest19_00472b7c(GenObj_rest19_arg0_88c24c *object)
{
  GenFrame_00472b7c frame;
  u8 state;
  s32 state2;
  u32 state3;
  s32 state4;
  GenObj_rest19_00472b7c_ptr *entry;
  s32 state5;
  if (((u32) object->f_10) < ((u32) object->f_14))
  {
    state5 = 0;
    state2 = GT_LOAD_FN(GenVfn_00472b7c_2, GT_LOAD_P(GenVt_00472b7c_object, object->f_0)->f_34)(object, 0xffffffff);
    if (state2 == (-1))
    {
      state = object->f_82;
      goto label_1;
    }
  }
  state5 = 1;
  state = object->f_82;
  label_1:
  if (state != '\0')
  {
    if (((void *) GT_LOAD_P(GenObj_rest19_00472b7c_ptr, object->f_90)) == 0)
    {
      gen_callee_0bbefe_003569fc();
    }
    state2 = GT_LOAD_FN(GenVfn_00472b7c_1, GT_LOAD_P(GenVt_00472b7c_obj1, ((GenObj_rest19_00472b7c_obj1 *) GT_LOAD_P(GenObj_rest19_00472b7c_ptr, object->f_90))->f_0)->f_18)(((GenObj_rest19_00472b7c_obj1 *) GT_LOAD_P(GenObj_rest19_00472b7c_ptr, object->f_90)));
    if (state2 == 0)
    {
      state2 = 0;
      if (state5 != 0)
      {
        entry = GT_LOAD_P(GenObj_rest19_00472b7c_ptr, object->f_90);
        while (state3 = GT_LOAD_FN(GenVfn_00472b7c_3, GT_LOAD_P(GenVt_00472b7c_ptr, entry->f_0)->f_c)(entry, R8U_A((void *) object) + 0x48, frame.f_bc, frame.f_3c, &frame.f_c0), state3 != 2)
        {
          if (state3 < 2)
          {
            state2 = frame.f_c0 - ((s32) R8U_A(frame.f_bc));
            if ((0 < state2) && ((state4 = gen_callee_cd1209_fix65ff5f_0035d7a8(R8U_P(R8U_A((void *) object) + 0x24), frame.f_bc, state2), state2 != state4)))
              break;
          }
          if (state3 != 1)
            goto label_2;
          label_3:
          if (state2 < 1)
            goto label_2;

          if (state5 == 0)
          {
            return 0;
          }
          entry = GT_LOAD_P(GenObj_rest19_00472b7c_ptr, object->f_90);
        }

        state5 = 0;
        if (state3 == 1)
          goto label_3;
        label_2:
        if (state5 != 0)
        {
          state2 = GT_LOAD_FN(GenVfn_00472b7c_2, GT_LOAD_P(GenVt_00472b7c_object, object->f_0)->f_34)(object, 0xffffffff);
          if (state2 == (-1))
          {
            return 0;
          }
          return 1;
        }

      }
      state5 = 0;
    }
  }

  return state5;
}
