/* GT PSP EBOOT 0x00438898 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_00438898(GenObj_t31_arg0_81b457 *object, GenObj_t31_arg2_762fe6 *object2, GenObj_t31_arg2_762fe6 *object3)
{
  GenFrame_00438898 frame;
  u32 word;
  void *handle;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  void *handle2;
  GenObj_t31_arg2_762fe6 *entry;
  GenObj_t31_arg2_762fe6 *entry2;
  u8 *handle3;
  s32 offset;
  void *handle4;
  entry2 = GT_LOAD_P(GenObj_t31_arg2_762fe6, object->f_4);
  if (R8U_A(entry2) != R8U_A((void *) GT_LOAD_P(void, object->f_8)))
  {
    handle3 = 0;
    if (entry2 != 0)
    {
      entry2->f_8 = entry2[-1].f_8;
      entry2->f_0 = entry2[-1].f_0;
      entry2->f_4 = entry2[-1].f_4;
      handle3 = (void *) GT_LOAD_P(GenObj_t31_arg2_762fe6, object->f_4);
    }
    entry = (void *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc)));
    handle4 = R8U_P(((s32) ((u32) ((((s32) R8U_A(entry)) - ((s32) R8U_A(object2))) >> 2) * 0xaaaaaaabu)));
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle3) + 0xc));
    handle3 = 0;
    word = object3->f_8;
    word2 = object3->f_0;
    word4 = object3->f_4;
    entry2 = entry;
    if (0 < R8U_A(handle4))
    {
      while (1)
      {
        word3 = entry2[-2].f_8;
        word5 = entry2[-1].f_8;
        handle3 = R8U_P(R8U_A(handle3) + 1);
        entry->f_0 = entry2[-3].f_0;
        entry->f_4 = word3;
        entry->f_8 = word5;
        if (R8U_A(handle4) == R8U_A(handle3))
          break;
        entry = R8U_P(R8U_A((void *) entry) + (-12));
        entry2 = R8U_P(R8U_A((void *) entry2) + (-12));
      }

    }
    object2->f_4 = word4;
    object2->f_0 = word2;
    object2->f_8 = word;
    return;
  }
  handle3 = R8U_P(object->f_0);
  handle = R8U_P(((s32) ((u32) ((((s32) R8U_A(entry2)) - R8U_A(handle3)) >> 2) * 0xaaaaaaabu)));
  if (R8U_A(handle) == 0x15555555)
  {
    handle = gen_callee_00356ddc(gen_str_004b06e0);
  }
  handle2 = R8U_P(1);
  if (handle == 0)
  {
    label_1:
    handle4 = R8U_P(R8U_A(handle2) * 0xc);

  }
  else
  {
    handle2 = R8U_P(R8U_A(handle) << 1);
    handle4 = R8U_P(-4);
    if (R8U_A(handle) <= R8U_A(handle2))
    {
      offset = 0;
      handle4 = 0;
      if (handle2 == 0)
        goto label_2;
      goto label_1;
    }
  }
  offset = gen_callee_00331da0(handle4);
  handle3 = R8U_P(object->f_0);
  label_2:
  entry2 = gen_callee_00438800(handle3, object2, offset, frame.f_2e);

  if (entry2 != 0)
  {
    word = object3->f_0;
    word2 = object3->f_4;
    entry2->f_8 = object3->f_8;
    entry2->f_0 = word;
    entry2->f_4 = word2;
  }
  handle3 = gen_callee2_00438800(object2, GT_LOAD_P(GenObj_t31_arg2_762fe6, object->f_4), R8U_P(R8U_A((void *) entry2) + 0xc), &frame.f_2f);
  gen_callee_004387f0(object->f_0, GT_LOAD_P(GenObj_t31_arg2_762fe6, object->f_4), &frame.f_30);
  if (object->f_0 != 0)
  {
    gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
  }
  GT_STORE_P(object->f_8 , R8U_P(offset + R8U_A(handle4)));
  GT_STORE_P(object->f_4 , (void *) handle3);
  object->f_0 = offset;
  return;
}
