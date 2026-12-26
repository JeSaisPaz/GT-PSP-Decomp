/* GT PSP EBOOT 0x0042809c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_0042809c(GenObj_t31_arg0_11dcc8 *object, u32 *object2, u32 *object3)
{
  GenFrame_0042809c frame;
  void *handle;
  void *handle2;
  void *handle3;
  u32 *cursor;
  void *handle4;
  void *handle5;
  void *handle6;
  u32 word;
  cursor = GT_LOAD_P(void, object->f_4);
  if (R8U_A(cursor) != R8U_A(object->f_8))
  {
    if (cursor == 0)
    {
      handle4 = 0;
    }
    else
    {
      *cursor = cursor[-1];
      handle4 = GT_LOAD_P(void, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle4) + 4));
    word = *object3;
    gen_callee_00375bac(R8U_P(R8U_A(handle4) - (((R8U_A(handle4) + (-4)) - ((s32) R8U_A(object2))) & 0xfffffffcU)), object2, (((R8U_A(handle4) + (-4)) - ((s32) R8U_A(object2))) & 0xfffffffcU));
    *object2 = word;
    return;
  }
  handle = R8U_P((((s32) R8U_A(cursor)) - ((s32) R8U_A((void *) GT_LOAD_P(void, object->f_0)))) >> 2);
  if (R8U_A(handle) == 0x3fffffff)
  {
    handle = gen_callee_00356ddc(gen_str_004ade6c);
  }
  handle5 = R8U_P(1);
  if (handle != 0)
  {
    handle5 = R8U_P(R8U_A(handle) << 1);
    handle4 = R8U_P(-4);
    if (R8U_A(handle5) < R8U_A(handle))
      goto label_1;
  }
  handle4 = R8U_P(R8U_A(handle5) << 2);
  label_1:
  handle2 = gen_callee_00257c20(handle4, 4);

  cursor = gen_callee_00427f70(GT_LOAD_P(void, object->f_0), object2, R8U_A(handle2));
  if (cursor != 0)
  {
    *cursor = *object3;
  }
  handle3 = gen_callee_00427f70(object2, GT_LOAD_P(void, object->f_4), R8U_P(R8U_A((void *) cursor) + 4));
  gen_callee_00427f60(GT_LOAD_P(void, object->f_0), GT_LOAD_P(void, object->f_4), &frame.f_30);
  handle6 = GT_LOAD_P(void, object->f_0);
  if (handle6 != 0)
  {
    gen_callee_00257c54(handle6, ((object->f_8 - R8U_A(handle6)) >> 2) << 2, 4);
  }
  object->f_8 = R8U_P(R8U_A(handle2) + R8U_A(handle4));
  GT_STORE_P(object->f_4 , handle3);
  GT_STORE_P(object->f_0 , handle2);
  return;
}
