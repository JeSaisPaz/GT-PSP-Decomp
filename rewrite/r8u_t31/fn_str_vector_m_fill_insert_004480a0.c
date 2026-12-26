/* GT PSP EBOOT 0x004480a0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_004480a0(GenObj_t31_arg0_074413 *object, void *value2, u32 value3, GenObj_t31_arg3_e6d4a9 *object4)
{
  GenFrame_004480a0 frame;
  u32 *handle;
  u32 word;
  void *handle2;
  u32 word2;
  u32 word3;
  void *handle3;
  GenObj_t31_arg3_e6d4a9 *entry;
  void *handle4;
  void *handle5;
  GenObj_t31_arg3_e6d4a9 *entry2;
  GenObj_t31_arg3_e6d4a9 *entry3;
  u32 *handle6;
  s32 offset;
  frame.f_40[0] = value3;
  if (value3 == 0)
  {
    return;
  }
  handle6 = GT_LOAD_P(void, object->f_4);
  if (value3 <= ((u32) (((s32) ((u32) ((object->f_8 - ((s32) R8U_A(handle6))) >> 4) * 0xb6db6db7u)))))
  {
    entry = R8U_P(R8U_A((void *) object4) + 0x70);
    entry2 = (void *) frame.f_b4;
    do
    {
      word = object4->f_4;
      word2 = object4->f_8;
      word3 = object4->f_c;
      entry2->f_0 = object4->f_0;
      object4 = R8U_P(R8U_A((void *) object4) + 0x10);
      entry2->f_4 = word;
      entry2->f_8 = word2;
      entry2->f_c = word3;
      entry2 = R8U_P(R8U_A((void *) entry2) + 0x10);
    }
    while (R8U_A(object4) != R8U_A(entry));
    handle2 = R8U_P((((s32) R8U_A(handle6)) - ((s32) R8U_A((void *) value2))) >> 4);
    if (((u32) (R8U_A(handle2) * (-0x49249249))) <= value3)
    {
      gen_callee_00446e48(handle6, value3 + (R8U_A(handle2) * 0x49249249), frame.f_b4, &frame.f_bb);
      handle5 = R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + ((frame.f_40[0] + (R8U_A(handle2) * 0x49249249)) * 0x70));
      GT_STORE_P(object->f_4 , handle5);
      gen_callee_004470d0(value2, handle6, handle5, &frame.f_bc);
      GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (R8U_A(handle2) * 0x10)));
      gen_callee_00447078(value2, R8U_A(handle6), frame.f_b4);
      return;
    }
    gen_callee_00446d04(R8U_P(R8U_A((void *) handle6) + ((value3 * (-0x1c)) * 4)), handle6, handle6, frame.f_ba);
    handle2 = R8U_P(((s32) ((u32) ((R8U_A((void *) value2) + ((s32) (R8U_A((void *) handle6) + ((frame.f_40[0] * (-0x1c)) * 4)))) >> 4) * 0xb6db6db7u)));
    GT_STORE_P(object->f_4 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_4)) + (frame.f_40[0] * 0x70)));
    if (0 < R8U_A(handle2))
    {
      handle5 = 0;
      entry2 = R8U_P(R8U_A((void *) handle6) + ((frame.f_40[0] * (-0x1c)) * 4));
      do
      {
        handle6 = R8U_P(R8U_A((void *) handle6) + (-112));
        entry = R8U_P(R8U_A((void *) entry2) + (-112));
        entry3 = (void *) handle6;
        do
        {
          word = entry->f_4;
          word2 = entry->f_8;
          word3 = entry->f_c;
          entry3->f_0 = entry->f_0;
          entry = R8U_P(R8U_A((void *) entry) + 0x10);
          entry3->f_4 = word;
          entry3->f_8 = word2;
          entry3->f_c = word3;
          entry3 = R8U_P(R8U_A((void *) entry3) + 0x10);
        }
        while (R8U_A(entry) != R8U_A(entry2));
        handle5 = R8U_P(R8U_A(handle5) + 1);
        entry2 = R8U_P(R8U_A((void *) entry2) + (-112));
      }
      while (R8U_A(handle2) != R8U_A(handle5));
    }
    gen_callee_00447078(value2, R8U_P(R8U_A((void *) value2) + (frame.f_40[0] * 0x70)), frame.f_b4);
    return;
  }
  handle5 = R8U_P(object->f_0);
  handle2 = R8U_P((((s32) R8U_A(handle6)) - R8U_A(handle5)) >> 4);
  handle4 = R8U_P(R8U_A(handle2) * (-0x49249249));
  frame.f_b8 = R8U_A(handle4);
  if (((R8U_A(handle2) * 0x49249249) + 0x2492492U) < value3)
  {
    gen_callee3_00356ddc(gen_str_004b0afc);
  }
  handle = frame.f_40;
  if (value3 <= R8U_A(handle4))
  {
    handle = &frame.f_b8;
  }
  handle3 = R8U_P(R8U_A(handle4) + (*handle));
  handle2 = R8U_P(-0x20);
  if (R8U_A(handle4) <= R8U_A(handle3))
  {
    offset = 0;
    handle2 = 0;
    if (handle3 == 0)
      goto label_1;
    handle2 = R8U_P(R8U_A(handle3) * 0x70);
  }
  offset = gen_callee_00331da0(handle2);
  handle5 = R8U_P(object->f_0);
  label_1:
  handle5 = gen_callee_004473c0(handle5, value2, offset, &frame.f_bd);

  gen_callee_0044735c(handle5, R8U_P(frame.f_40[0]), object4, &frame.f_be);
  handle5 = gen_callee2_004473c0(value2, GT_LOAD_P(void, object->f_4), R8U_P((frame.f_40[0] * 0x70) + R8U_A(handle5)), &frame.f_bf);
  gen_callee_004458b4(object->f_0, GT_LOAD_P(void, object->f_4), &frame.f_c0);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  object->f_8 = R8U_P(offset + R8U_A(handle2));
  GT_STORE_P(object->f_4 , handle5);
  object->f_0 = offset;
  return;
}
