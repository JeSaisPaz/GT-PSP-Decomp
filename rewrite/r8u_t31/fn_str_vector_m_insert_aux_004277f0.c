/* GT PSP EBOOT 0x004277f0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_004277f0(GenObj_t31_arg0_4e8a8c *object, GenObj_t31_arg2_5f5451 *value2, GenObj_t31_arg2_5f5451 *value3)
{
  GenFrame_004277f0 frame;
  u32 state;
  GenObj_t31_arg2_5f5451 *entry;
  u32 state2;
  GenObj_t31_arg2_5f5451 *entry2;
  u8 *handle;
  u32 *handle2;
  u32 *handle3;
  void *cursor;
  entry2 = GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_4);
  if (R8U_A(entry2) != R8U_A(GT_LOAD_P(void, object->f_8)))
  {
    handle = 0;
    if (entry2 != 0)
    {
      gen_callee_0026572c(entry2, R8U_P(R8U_A((void *) entry2) + (-12)));
      entry2->f_4 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) entry2) + (-8))));
      gen_callee_00272abc(R8U_P(R8U_P(R8U_A((void *) entry2) + 8)), R8U_P(R8U_A((void *) entry2) + (-4)));
      handle = (void *) GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle) + 0xc));
    gen_callee_0026572c(frame.f_3c, R8U_A(value3));
    frame.f_38 = value3->f_4;
    gen_callee_00272abc(&frame.f_34, R8U_P(R8U_A((void *) value3) + 8));
    handle = (void *) GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_4);
    entry2 = R8U_P(((s32) ((u32) ((R8U_A((void *) value2) + (R8U_A(handle) + (-0x18))) >> 2) * 0xaaaaaaabu)));
    if (0 < R8U_A(entry2))
    {
      handle3 = (void *) R8U_P(R8U_P(R8U_A(handle) + (-0x14)));
      handle2 = (u32 *) R8U_P(R8U_P(R8U_A(handle) + (-0x20)));
      cursor = 0;
      entry = R8U_P(R8U_A(handle) + (-0xc));
      handle = R8U_P(R8U_A(handle) + (-0x18));
      do
      {
        gen_callee_0026623c(R8U_P(R8U_A((void *) entry) + (-12)), R8U_P(R8U_A(handle) + (-0xc)));
        *handle3 = *handle2;
        if ((R8U_A((void *) entry) + (-4)) != (R8U_A(handle) + (-4)))
        {
          gen_callee4_00257ad8(R8U_P(R8U_A((void *) entry) + (-4)), *((u32 *) R8U_P(R8U_P(R8U_A(handle) + (-4)))));
        }
        cursor = R8U_P(R8U_A((void *) cursor) + 1);
        handle2 = R8U_P(R8U_A((void *) handle2) + (-12));
        handle3 = R8U_P(R8U_A((void *) handle3) + (-12));
        entry = R8U_P(R8U_A((void *) entry) + (-0xc));
        handle = R8U_P(R8U_A(handle) + (-0xc));
      }
      while (R8U_A(entry2) != R8U_A(cursor));
    }
    gen_callee_0026623c(R8U_A(value2), R8U_A(frame.f_3c));
    value2->f_4 = frame.f_38;
    if (R8U_A((u32 *) R8U_P(R8U_P(R8U_A((void *) value2) + 8))) != R8U_A(&frame.f_34))
    {
      gen_callee5_00257ad8((u32 *) R8U_P(R8U_P(R8U_A((void *) value2) + 8)), frame.f_34);
    }
    gen_callee_002579ec(&frame.f_34);
    gen_callee_00265d68(frame.f_3c);
    return;
  }
  state = ((s32) ((u32) (((s32) (((void *) entry2) - ((void *) GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_0)))) >> 2) * 0xaaaaaaabu));
  if (state == 0x15555555)
  {
    state = gen_callee2_00356ddc(gen_str_004adca0);
  }
  state2 = 1;
  if (state != 0)
  {
    state2 = state << 1;
    entry2 = R8U_P(-4);
    if (state2 < state)
      goto label_1;
  }
  entry2 = R8U_P(state2 * 0xc);
  label_1:
  handle = gen_callee_00257c20(entry2, 4);

  entry = gen_callee_0042776c(GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_0), value2, R8U_A(handle));
  if (entry != 0)
  {
    gen_callee_0026572c(entry, R8U_A(value3));
    entry->f_4 = value3->f_4;
    gen_callee2_00272abc(R8U_P(R8U_A((void *) entry) + 8), R8U_P(R8U_A((void *) value3) + 8));
  }
  entry = gen_callee_0042776c(value2, GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_4), R8U_P(R8U_A(entry) + 0xc));
  gen_callee_00427500(GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_0), GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_4), &frame.f_40);
  cursor = GT_LOAD_P(GenObj_t31_arg2_5f5451, object->f_0);
  if (cursor != 0)
  {
    gen_callee_00257c54(cursor, ((GT_LOAD_P(void, object->f_8) - cursor) >> 2) << 2, 4);
  }
  GT_STORE_P(object->f_8 , R8U_P(R8U_A(handle) + R8U_A(entry2)));
  GT_STORE_P(object->f_4 , entry);
  GT_STORE_P(object->f_0 , (void *) handle);
  return;
}
