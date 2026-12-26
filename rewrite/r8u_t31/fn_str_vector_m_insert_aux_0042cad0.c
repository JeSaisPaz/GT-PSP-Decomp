/* GT PSP EBOOT 0x0042cad0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_0042cad0(GenObj_t31_arg0_82d272 *object, void *value2, void *value3)
{
  GenFrame_0042cad0 frame;
  u32 state;
  u32 state2;
  void *handle;
  void *handle2;
  void *handle3;
  void *cursor;
  handle = GT_LOAD_P(void, object->f_4);
  if (R8U_A(handle) != R8U_A(GT_LOAD_P(void, object->f_8)))
  {
    handle2 = 0;
    if (handle != 0)
    {
      gen_callee2_00384f44(handle, R8U_P(R8U_A((void *) handle) + (-4)));
      handle2 = GT_LOAD_P(void, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle2) + 4));
    gen_callee3_00384f44(frame.f_2c, value3);
    handle = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (-8));
    handle2 = R8U_P(((s32) (((void *) handle) - ((void *) value2))) >> 2);
    if (0 < R8U_A(handle2))
    {
      cursor = 0;
      handle3 = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (-8));
      do
      {
        handle = R8U_P(R8U_A((void *) handle) + (-4));
        cursor = R8U_P(R8U_A(cursor) + 1);
        gen_callee_003815e0(handle3, handle);
        handle3 = R8U_P(R8U_A((void *) handle3) + (-4));
      }
      while (R8U_A(handle2) != R8U_A(cursor));
    }
    gen_callee2_003815e0(value2, frame.f_2c);
    if (R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c[0])) + (-0xc)))) == R8U_A(gen_arru8_00570fd0))
    {
      return;
    }
    handle = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c[0])) + (-4)), 0xffffffff);
    if (R8U_A(handle) < 1)
    {
      gen_callee_0038142c((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c[0])) + (-0xc))), &frame.f_30);
      return;
    }
    return;
  }
  state = ((s32) (((void *) handle) - ((void *) GT_LOAD_P(void, object->f_0)))) >> 2;
  if (state == 0x3fffffff)
  {
    state = gen_callee2_00356ddc(gen_str_004aeda0);
  }
  state2 = 1;
  if (state != 0)
  {
    state2 = state << 1;
    handle = R8U_P(-4);
    if (state2 < state)
      goto label_1;
  }
  handle = R8U_P(state2 << 2);
  label_1:
  handle2 = gen_callee_00257c20(handle, 4);

  handle3 = gen_callee_0042ca6c(GT_LOAD_P(void, object->f_0), value2, R8U_A(handle2));
  if (handle3 != 0)
  {
    gen_callee2_00384f44(handle3, R8U_A(value3));
  }
  handle3 = gen_callee_0042ca6c(value2, GT_LOAD_P(void, object->f_4), R8U_P(R8U_A((void *) handle3) + 4));
  gen_callee_0042c9e8(GT_LOAD_P(void, object->f_0), GT_LOAD_P(void, object->f_4), &frame.f_2f);
  cursor = GT_LOAD_P(void, object->f_0);
  if (cursor != 0)
  {
    gen_callee_00257c54(cursor, ((((void *) GT_LOAD_P(void, object->f_8)) - cursor) >> 2) << 2, 4);
  }
  GT_STORE_P(object->f_8 , R8U_P(R8U_A((void *) handle) + R8U_A(handle2)));
  GT_STORE_P(object->f_4 , handle3);
  GT_STORE_P(object->f_0 , handle2);
  return;
}
