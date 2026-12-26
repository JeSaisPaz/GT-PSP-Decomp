/* GT PSP EBOOT 0x004435c8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_004435c8(GenObj_t31_arg0_257d42 *object, u32 *object2, u32 *object3)
{
  GenFrame_004435c8 frame;
  void *handle;
  u32 *cursor;
  void *handle2;
  u32 state;
  u32 word;
  u32 state2;
  u32 word2;
  s32 offset;
  cursor = GT_LOAD_P(void, object->f_4);
  if (R8U_A(cursor) != R8U_A((void *) GT_LOAD_P(void, object->f_8)))
  {
    if (cursor == 0)
    {
      handle2 = 0;
    }
    else
    {
      *cursor = cursor[-1];
      handle2 = GT_LOAD_P(void, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle2) + 4));
    word2 = *object3;
    gen_callee_00375bac(R8U_P(R8U_A(handle2) - (((R8U_A(handle2) + (-4)) - ((s32) R8U_A(object2))) & 0xfffffffcU)), object2, (((R8U_A(handle2) + (-4)) - ((s32) R8U_A(object2))) & 0xfffffffcU));
    *object2 = word2;
    return;
  }
  state = (((s32) R8U_A(cursor)) - object->f_0) >> 2;
  if (state == 0x3fffffff)
  {
    gen_callee3_00356ddc(gen_str_004b0ad4);
    state = 0x3fffffff;
  }
  state2 = 1;
  if (state == 0)
  {
    label_1:
    handle2 = R8U_P(state2 << 2);

  }
  else
  {
    state2 = state << 1;
    handle2 = R8U_P(-4);
    if (state <= state2)
    {
      offset = 0;
      handle2 = 0;
      if (state2 == 0)
        goto label_2;
      goto label_1;
    }
  }
  offset = gen_callee_00331da0(handle2);
  label_2:
  cursor = gen_callee_00442f64((u32 *) ((__INTPTR_TYPE__) object->f_0), (u32 *) object2, (u32 *) ((__INTPTR_TYPE__) offset));

  if (cursor != 0)
  {
    *cursor = *object3;
  }
  handle = gen_callee2_00442f64(object2, GT_LOAD_P(void, object->f_4), R8U_P(R8U_A((void *) cursor) + 4), frame.f_2f);
  gen_callee_003b78f8(object->f_0, GT_LOAD_P(void, object->f_4), &frame.f_30);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  GT_STORE_P(object->f_8 , R8U_P(offset + R8U_A(handle2)));
  GT_STORE_P(object->f_4 , handle);
  object->f_0 = offset;
  return;
}
