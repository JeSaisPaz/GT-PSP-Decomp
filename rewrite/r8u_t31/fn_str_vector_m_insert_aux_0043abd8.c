/* GT PSP EBOOT 0x0043abd8 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_0043abd8(GenObj_t31_arg0_5f4b86 *object, GenObj_t31_arg2_aa8212 *object2, GenObj_t31_arg2_aa8212 *object3)
{
  GenFrame_0043abd8 frame;
  void *handle;
  u32 word;
  u32 state;
  u32 word2;
  GenObj_t31_0043abd8_ptr2 *entry;
  u32 state2;
  GenObj_t31_0043abd8_ptr2 *entry2;
  u8 *handle2;
  s32 offset;
  u32 word3;
  float fvalue;
  entry2 = GT_LOAD_P(GenObj_t31_0043abd8_ptr2, object->f_4);
  if (R8U_A(entry2) != R8U_A((void *) GT_LOAD_P(void, object->f_8)))
  {
    handle2 = 0;
    if (entry2 != 0)
    {
      entry2->f_4 = entry2[-1].f_4;
      entry2->f_0 = entry2[-1].f_0;
      handle2 = (void *) GT_LOAD_P(GenObj_t31_0043abd8_ptr2, object->f_4);
    }
    entry = (void *) R8U_P(R8U_P(R8U_A(handle2) + (-8)));
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle2) + 8));
    offset = (((s32) R8U_A(entry)) - ((s32) R8U_A(object2))) >> 3;
    word3 = object3->f_0;
    fvalue = object3->f_4;
    handle2 = 0;
    entry2 = entry;
    if (offset < 1)
    {
      object2->f_0 = word3;
    }
    else
    {
      while (1)
      {
        word = gt_fpu_bits(entry2[-1].f_4);
        handle2 = R8U_P(R8U_A(handle2) + 1);
        entry->f_0 = entry2[-1].f_0;
        entry->f_4 = gt_fpu_from_bits(word);
        if (offset == R8U_A(handle2))
          break;
        entry = R8U_P(R8U_A((void *) entry) + (-8));
        entry2 = R8U_P(R8U_A((void *) entry2) + (-8));
      }

      object2->f_0 = word3;
    }
    object2->f_4 = fvalue;
    return;
  }
  state = (((s32) R8U_A(entry2)) - object->f_0) >> 3;
  if (state == 0x1fffffff)
  {
    gen_callee3_00356ddc(gen_str_004b0a90);
    state = 0x1fffffff;
  }
  state2 = 1;
  if (state == 0)
  {
    label_1:
    handle2 = R8U_P(state2 << 3);

  }
  else
  {
    state2 = state << 1;
    handle2 = R8U_P(-8);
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
  entry2 = gen_callee_0043ab40((void *) ((__INTPTR_TYPE__) object->f_0), (void *) object2, (void *) ((__INTPTR_TYPE__) offset));

  if (entry2 != 0)
  {
    word3 = object3->f_0;
    entry2->f_4 = object3->f_4;
    entry2->f_0 = word3;
  }
  handle = gen_callee2_0043ab40(object2, GT_LOAD_P(GenObj_t31_0043abd8_ptr2, object->f_4), R8U_P(R8U_A((void *) entry2) + 8), frame.f_2f);
  gen_callee_003cf19c(object->f_0, GT_LOAD_P(GenObj_t31_0043abd8_ptr2, object->f_4), &frame.f_30);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  GT_STORE_P(object->f_8 , R8U_P(offset + R8U_A(handle2)));
  GT_STORE_P(object->f_4 , handle);
  object->f_0 = offset;
  return;
}
