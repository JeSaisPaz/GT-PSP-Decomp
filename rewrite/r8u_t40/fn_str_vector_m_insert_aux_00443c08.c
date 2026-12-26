/* GT PSP EBOOT 0x00443c08 - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_vector_m_insert_aux_00443c08(GenObj_rest19_arg0_647d42 *object, GenObj_rest19_arg1_129224 *object2, GenObj_rest19_arg2_e708bb *object3)
{
  GenFrame_00443c08 frame;
  void *handle;
  void *handle2;
  void *handle3;
  u32 word;
  void *handle4;
  void *handle5;
  u32 state;
  u32 word2;
  u32 state2;
  GenObj_rest19_00443c08_ptr2 *entry;
  GenObj_rest19_00443c08_ptr2 *entry2;
  s32 offset;
  s32 offset2;
  entry2 = GT_LOAD_P(GenObj_rest19_00443c08_ptr2, object->f_4);
  if (R8U_A(entry2) != R8U_A((void *) GT_LOAD_P(void, object->f_8_ptr)))
  {
    offset = 0;
    if (entry2 != 0)
    {
      entry2->f_6 = entry2[-1].f_6;
      entry2->f_0 = entry2[-1].f_0;
      entry2->f_2 = entry2[-1].f_2;
      entry2->f_4 = entry2[-1].f_4;
      offset = R8U_A(GT_LOAD_P(GenObj_rest19_00443c08_ptr2, object->f_4));
    }
    GT_STORE_P(object->f_4 , R8U_P(offset + 8));
    entry = (GenObj_rest19_00443c08_ptr2 *) R8U_P(R8U_P(offset + (-8)));
    offset2 = (((s32) R8U_A(entry)) - ((s32) R8U_A(object2))) >> 3;
    word = object3->f_0;
    handle5 = (void *) GT_LOAD_P(void, object3->f_4);
    offset = 0;
    entry2 = entry;
    if (0 < offset2)
    {
      while (1)
      {
        handle = R8U_P(entry2[-1].f_2);
        handle2 = R8U_P(entry2[-1].f_4);
        handle3 = R8U_P(entry2[-1].f_6);
        offset = offset + 1;
        entry->f_0 = entry2[-1].f_0;
        entry->f_2 = (u16) R8U_A(handle);
        entry->f_4 = (u16) R8U_A(handle2);
        entry->f_6 = (u16) R8U_A(handle3);
        if (offset2 == offset)
          break;
        entry = R8U_P(R8U_A((void *) entry) + (-8));
        entry2 = R8U_P(R8U_A((void *) entry2) + (-8));
      }

    }
    object2->f_0 = word;
    GT_STORE_P(object2->f_4_ptr1 , handle5);
    return;
  }
  state = (((s32) R8U_A(entry2)) - object->f_0) >> 3;
  if (state == 0x1fffffff)
  {
    gen_callee_43cf43_00356ddc(gen_str_004b0ad4);
    state = 0x1fffffff;
  }
  state2 = 1;
  if (state == 0)
  {
    label_1:
    offset = state2 << 3;

  }
  else
  {
    state2 = state << 1;
    offset = -8;
    if (state <= state2)
    {
      offset2 = 0;
      offset = 0;
      if (state2 == 0)
        goto label_2;
      goto label_1;
    }
  }
  offset2 = gen_callee_888ce8_00331da0(offset);
  label_2:
  entry2 = gen_callee_097e4b_00443104((void *) ((__INTPTR_TYPE__) object->f_0), (void *) object2, (void *) ((__INTPTR_TYPE__) offset2));

  if (entry2 != 0)
  {
    handle = (void *) ((void *) (__INTPTR_TYPE__) *(u16 *) (void *) (((u8 *) object3) + 0x6));
    handle2 = (void *) ((void *) (__INTPTR_TYPE__) *(u16 *) (void *) (((u8 *) object3) + 0x2));
    handle3 = (void *) GT_LOAD_P(void, object3->f_4);
    entry2->f_0 = object3->f_0;
    entry2->f_2 = (u16) R8U_A(handle2);
    entry2->f_4 = (u16) R8U_A(handle3);
    entry2->f_6 = (u16) R8U_A(handle);
  }
  handle4 = gen_callee_719a57_fix1dd8b9_00443104(object2, GT_LOAD_P(GenObj_rest19_00443c08_ptr2, object->f_4), R8U_P(R8U_A((void *) entry2) + 8), frame.f_2f);
  gen_callee_bc3b08_004430f4(object->f_0, GT_LOAD_P(GenObj_rest19_00443c08_ptr2, object->f_4), &frame.f_30);
  if (object->f_0 != 0)
  {
    gen_callee_8940b3_00331254(object->f_0);
  }
  object->f_8 = offset2 + offset;
  GT_STORE_P(object->f_4_ptr1 , handle4);
  object->f_0 = offset2;
  return;
}
