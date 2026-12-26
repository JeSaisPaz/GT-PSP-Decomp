/* GT PSP EBOOT 0x00427298 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_00427298(GenObj_t31_arg0_82d272 *object, u32 *object2, void *value3)
{
  GenFrame_00427298 frame;
  u32 state;
  void *handle;
  u32 state2;
  void *handle2;
  void *handle3;
  void *cursor;
  u32 *handle4;
  u32 *handle5;
  void *handle6;
  handle2 = GT_LOAD_P(void, object->f_4);
  if (R8U_A(handle2) != R8U_A(GT_LOAD_P(void, object->f_8)))
  {
    handle3 = 0;
    if (handle2 != 0)
    {
      gen_callee_002aa3a8(handle2, R8U_P(R8U_A((void *) handle2) + (-4)));
      handle3 = GT_LOAD_P(void, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) handle3) + 4));
    gen_callee2_002aa3a8(frame.f_2c, value3);
    handle5 = (u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (-8)));
    handle2 = R8U_P((((s32) R8U_A(handle5)) - ((s32) R8U_A(object2))) >> 2);
    if (0 < R8U_A(handle2))
    {
      handle3 = 0;
      handle4 = (u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (-8)));
      do
      {
        handle5 = R8U_P(R8U_A((void *) handle5) + (-4));
        if (R8U_A(handle4) != R8U_A(handle5))
        {
          gen_callee_00257ad8(handle4, *handle5);
        }
        handle3 = R8U_P(R8U_A((void *) handle3) + 1);
        handle4 = R8U_P(R8U_A((void *) handle4) + (-4));
      }
      while (R8U_A(handle2) != R8U_A(handle3));
    }
    if (R8U_A(object2) != R8U_A(frame.f_2c))
    {
      gen_callee2_00257ad8(object2, R8U_P(frame.f_2c[0]));
    }
    gen_callee_002579ec(frame.f_2c);
    return;
  }
  state = ((s32) (((void *) handle2) - ((void *) GT_LOAD_P(void, object->f_0)))) >> 2;
  if (state == 0x3fffffff)
  {
    state = gen_callee2_00356ddc(gen_str_004adca0);
  }
  state2 = 1;
  if (state != 0)
  {
    state2 = state << 1;
    handle2 = R8U_P(-4);
    if (state2 < state)
      goto label_1;
  }
  handle2 = R8U_P(state2 << 2);
  label_1:
  handle3 = gen_callee_00257c20(handle2, 4);

  handle = gen_callee_00427234(GT_LOAD_P(void, object->f_0), object2, R8U_A(handle3));
  if (handle != 0)
  {
    gen_callee_002aa3a8(handle, R8U_A(value3));
  }
  handle6 = gen_callee_00427234(object2, GT_LOAD_P(void, object->f_4), R8U_P(R8U_A((void *) handle) + 4));
  gen_callee_00426d88(GT_LOAD_P(void, object->f_0), GT_LOAD_P(void, object->f_4), &frame.f_30);
  cursor = GT_LOAD_P(void, object->f_0);
  if (cursor != 0)
  {
    gen_callee_00257c54(cursor, ((((void *) GT_LOAD_P(void, object->f_8)) - cursor) >> 2) << 2, 4);
  }
  GT_STORE_P(object->f_8 , R8U_P(R8U_A(handle3) + R8U_A(handle2)));
  GT_STORE_P(object->f_4 , handle6);
  GT_STORE_P(object->f_0 , handle3);
  return;
}
