/* GT PSP EBOOT 0x0043912c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_0043912c(GenObj_t31_arg0_42cc3f *object, u32 *object2, u32 *object3)
{
  u32 state;
  u32 state2;
  u32 *cursor;
  void *handle;
  u32 word;
  void *handle2;
  u64 result;
  cursor = GT_LOAD_P(void, object->f_4);
  if (R8U_A(cursor) == R8U_A((void *) GT_LOAD_P(u8, object->f_8)))
  {
    handle = R8U_P((((s32) R8U_A(cursor)) - ((s32) R8U_A((void *) GT_LOAD_P(u32, object->f_0)))) >> 2);
    result = (((u64) 0x3fffffff) << 32) | ((u32) R8U_A(handle));
    if (R8U_A(handle) == 0x3fffffff)
    {
      result = gen_callee2_00356ddc(gen_str_004b0918);
    }
    state = (u32) result;
    state2 = 1;
    if ((state != 0) && ((state2 = state << 1, (state << 1) < state)))
    {
      state2 = (u32) (((u64) result) >> 0x20);
    }
    if (0x3fffffff < state2)
    {
      gen_callee_003569c8();
    }
    handle = gen_callee_0035e344(state2 * 4);
    handle2 = R8U_P(((s32) R8U_A(object2)) - ((s32) R8U_A((void *) GT_LOAD_P(u32, object->f_0))));
    cursor = (u32 *) R8U_P(R8U_P(R8U_A((void *) handle) + R8U_A(handle2)));
    gen_callee2_00375bac(R8U_A(handle), GT_LOAD_P(u32, object->f_0), R8U_A(handle2));
    if (cursor == 0)
    {
      handle2 = GT_LOAD_P(void, object->f_4);
    }
    else
    {
      *cursor = *object3;
      handle2 = GT_LOAD_P(void, object->f_4);
    }
    gen_callee2_00375bac(R8U_P(R8U_A((void *) cursor) + 4), object2, R8U_P(R8U_A(handle2) - ((s32) R8U_A(object2))));
    if (GT_LOAD_P(u32, object->f_0) != 0)
    {
      gen_callee_00360654(*((u32 *) (((u8 *) object) + 0x0)));
    }
    GT_STORE_P(object->f_8 , R8U_P(R8U_A((void *) handle) + (state2 * 4)));
    GT_STORE_P(object->f_4 , R8U_P(((s32) (R8U_A((void *) cursor) + 4)) + (R8U_A(handle2) - ((s32) R8U_A(object2)))));
    GT_STORE_P(object->f_0 , handle);
  }
  else
  {
    if (cursor == 0)
    {
      handle = 0;
    }
    else
    {
      *cursor = cursor[-1];
      handle = GT_LOAD_P(void, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) handle) + 4));
    word = *object3;
    gen_callee_00375bac(R8U_P(R8U_A((void *) handle) - ((R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + (-4)))) - ((s32) R8U_A(object2))) & 0xfffffffcU)), object2, ((R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle) + (-4)))) - ((s32) R8U_A(object2))) & 0xfffffffcU));
    *object2 = word;
  }
  return;
}
