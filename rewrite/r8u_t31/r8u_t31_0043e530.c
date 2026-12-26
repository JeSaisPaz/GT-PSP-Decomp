/* GT PSP EBOOT 0x0043e530 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_446319 *r8u_t31_0043e530(GenObj_t31_arg0_446319 *object, u32 *object2, void *value3)
{
  s32 state;
  GenObj_t31_0043e530_ptr *entry;
  s32 state2;
  u32 *handle;
  s32 offset;
  state = ((s32) R8U_A(object2)) - ((s32) R8U_A(object));
  if (0 < (state >> 4))
  {
    offset = 0;
    entry = GT_LOAD_P(GenObj_t31_0043e530_ptr, object->f_0);
    while (1)
    {
      offset = offset + 1;
      state2 = gen_callee4_00331fd8(R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_0043e530_1, entry->f_0)), value3);
      if (state2 == 0)
      {
        return object;
      }
      state2 = gen_callee4_00331fd8(R8U_P(GT_LOAD_P(GenObj_t31_0043e530_ptr, GT_LOAD_P(GenObj_t31_arg0_446319, object->f_4)->f_0)), value3);
      if (state2 == 0)
      {
        return (void *) (&object->f_4);
      }
      state2 = gen_callee4_00331fd8(R8U_P(GT_LOAD_P(GenObj_t31_GenObjNest_0043e530_1, object->f_8)->f_0), value3);
      if (state2 == 0)
      {
        return (void *) (&object->f_8);
      }
      entry = R8U_P(R8U_A((void *) object) + 0xc);
      handle = R8U_P(R8U_A((void *) object) + 0xc);
      object = R8U_P(R8U_A((void *) object) + 0x10);
      state2 = gen_callee4_00331fd8(R8U_P(GT_LOAD_P(GenObj_t31_GenObjNest_0043e530_1, entry->f_0)->f_0), value3);
      if (state2 == 0)
      {
        return (void *) handle;
      }
      if ((state >> 4) == offset)
        break;
      entry = GT_LOAD_P(GenObj_t31_0043e530_ptr, object->f_0);
    }

    state = ((s32) R8U_A(object2)) - ((s32) R8U_A(object));
  }
  state = state >> 2;
  if (state != 2)
  {
    if (state != 3)
    {
      if (state != 1)
      {
        return (void *) object2;
      }
      entry = GT_LOAD_P(GenObj_t31_0043e530_ptr, object->f_0);
      goto label_1;
    }
    state = gen_callee4_00331fd8(R8U_P(GT_LOAD_P(GenObj_t31_GenObjNest_0043e530_1, GT_LOAD_P(GenObj_t31_0043e530_ptr, object->f_0)->f_0)), value3);
    if (state == 0)
    {
      return object;
    }
    object = (void *) (&object->f_4);
  }
  state = gen_callee4_00331fd8(R8U_P(GT_LOAD_P(GenObj_t31_GenObjNest_0043e530_1, GT_LOAD_P(GenObj_t31_0043e530_ptr, object->f_0)->f_0)), value3);
  if (state == 0)
  {
    return object;
  }
  object = R8U_P(R8U_A((void *) object) + 4);
  entry = GT_LOAD_P(GenObj_t31_0043e530_ptr, object->f_0);
  label_1:
  state = gen_callee4_00331fd8(R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_0043e530_1, entry->f_0)), value3);

  if (state == 0)
  {
    return object;
  }
  return (void *) object2;
}
