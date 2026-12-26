/* GT PSP EBOOT 0x00453080 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_5d6ae0 *r8u_t31_00453080(GenObj_t31_arg0_5d6ae0 *object, u8 *object2, s32 value3, u8 value4)
{
  GenFrame_00453080 frame;
  u8 *handle;
  u32 state;
  u8 *handle2;
  u32 state2;
  GenObj_t31_00453080_tmp3 *entry;
  u8 *handle3;
  GenObj_t31_00453080_ptr4 *entry2;
  object->f_4 = 0;
  gen_callee_00451fdc(frame.f_30, object, 1);
  if (frame.f_30[0] != '\0')
  {
    entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00453080_tmp3, object->f_0)) + (-0xc)))))) + 0x78)))));
    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00453080_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
    {
      state = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_00453080_1, entry2->f_8)->f_0;
    }
    else
    {
      state = GT_LOAD_FN(GenVfn_00453080_1, GT_LOAD_P(GenVt_00453080_ptr4, entry2->f_0)->f_24)(entry2);
    }
    if (value3 <= (object->f_4 + 1))
    {
      label_1:
      if (state == 0xffffffff)
      {
        state = 2;
      }
      else
      {
        state = 0;
      }

      goto label_2;
    }
    if (state == 0xffffffff)
    {
      state = 2;
      goto label_2;
    }
    handle = object2;
    if (state != value4)
    {
      do
      {
        object2 = R8U_P(R8U_A((void *) handle) + 1);
        *handle = (s8) state;
        handle3 = (void *) GT_LOAD_P(GenObj_t31_GenObjNest_00453080_1, entry2->f_8);
        handle2 = GT_LOAD_P(void, entry2->f_c);
        object->f_4 = object->f_4 + 1;
        if (R8U_A(handle3) < R8U_A(handle2))
        {
          state2 = (u32) (*handle3);
          GT_STORE_P(entry2->f_8 , R8U_P((s32) (R8U_A((void *) handle3) + 1)));
        }
        else
        {
          state2 = GT_LOAD_FN(GenVfn_00453080_1, GT_LOAD_P(GenVt_00453080_ptr4, entry2->f_0)->f_28)(entry2);
        }
        state = 0xffffffff;
        if (state2 != 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00453080_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
          {
            state = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_00453080_1, entry2->f_8)->f_0;
          }
          else
          {
            state = GT_LOAD_FN(GenVfn_00453080_1, GT_LOAD_P(GenVt_00453080_ptr4, entry2->f_0)->f_24)(entry2);
          }
        }
        if (value3 <= (object->f_4 + 1))
          goto label_1;
        if (state == 0xffffffff)
        {
          state = 2;
          goto label_2;
        }
        handle = object2;
      }
      while (value4 != state);
      state = 0;
      goto label_2;
    }
  }
  state = 0;
  label_2:
  if (0 < value3)
  {
    *object2 = 0;
  }

  if (object->f_4 == 0)
  {
    state = state | 4;
  }
  else
    if (state == 0)
  {
    return object;
  }
  entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00453080_tmp3, object->f_0)) + (-0xc))))));
  gen_callee_00450cfc(entry, entry->f_14 | state);
  return object;
}
