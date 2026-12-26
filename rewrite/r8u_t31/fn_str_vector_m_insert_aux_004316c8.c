/* GT PSP EBOOT 0x004316c8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_insert_aux_004316c8(GenObj_t31_arg0_9c4c60 *object, GenObj_t31_arg2_1799ec *object2, GenObj_t31_arg2_1799ec *object3)
{
  GenFrame_004316c8 frame;
  GenObj_t31_004316c8_ptr *entry;
  void *handle;
  void *handle2;
  void *handle3;
  u8 *handle4;
  GenObj_t31_arg2_1799ec *entry2;
  void *handle5;
  u32 *handle6;
  u32 *cursor;
  void *handle7;
  entry2 = GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_4);
  if (R8U_A(entry2) != R8U_A(object->f_8))
  {
    handle5 = 0;
    if (entry2 != 0)
    {
      ((u32 *) entry2)[0] = ((u32 *) entry2)[-3];
      gen_callee3_002aa214(R8U_P(R8U_P(R8U_A((void *) entry2) + 4)), R8U_P(R8U_A((void *) entry2) + (-8)));
      entry2->f_8 = *((u8 *) R8U_P(R8U_P(R8U_A((void *) entry2) + (-4))));
      handle5 = GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_4);
    }
    GT_STORE_P(object->f_4 , R8U_P(R8U_A(handle5) + 0xc));
    frame.f_3c = object3->f_0;
    gen_callee3_002aa214(&frame.f_38, R8U_P(R8U_A((void *) object3) + 4));
    handle4 = (void *) GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_4);
    frame.f_34 = object3->f_8;
    entry2 = (void *) R8U_P(R8U_P(R8U_A(handle4) + (-0x18)));
    handle5 = R8U_P(((s32) ((u32) ((((s32) R8U_A(entry2)) - ((s32) R8U_A(object2))) >> 2) * 0xaaaaaaabu)));
    if (0 < R8U_A(handle5))
    {
      handle6 = (u32 *) R8U_P(R8U_P(R8U_A(handle4) + (-0x24)));
      handle7 = 0;
      cursor = (void *) entry2;
      do
      {
        entry2->f_0 = *handle6;
        if (R8U_A((u32 *) R8U_P(R8U_P(R8U_A(handle4) + (-0x14)))) != (R8U_A((void *) cursor) + (-8)))
        {
          gen_callee_00257ad8((u32 *) R8U_P(R8U_P(R8U_A(handle4) + (-0x14))), cursor[-2]);
        }
        entry = R8U_P(R8U_A((void *) handle6) + 8);
        handle7 = R8U_P(R8U_A(handle7) + 1);
        handle6 = R8U_P(R8U_A((void *) handle6) + (-12));
        entry2->f_8 = entry->f_0;
        entry2 = R8U_P(R8U_A((void *) entry2) + (-12));
        cursor = R8U_P(R8U_A((void *) cursor) + (-12));
        handle4 = R8U_P(R8U_A(handle4) + (-0xc));
      }
      while (R8U_A(handle5) != R8U_A(handle7));
    }
    object2->f_0 = frame.f_3c;
    if ((R8U_A((void *) object2) + 4) != R8U_A(&frame.f_38))
    {
      gen_callee3_00257ad8(R8U_P(R8U_A((void *) object2) + 4), frame.f_38);
    }
    object2->f_8 = frame.f_34;
    gen_callee_002579ec(&frame.f_38);
    return;
  }
  handle = R8U_P(((s32) ((u32) ((((s32) R8U_A(entry2)) - ((s32) R8U_A((void *) GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_0)))) >> 2) * 0xaaaaaaabu)));
  if (R8U_A(handle) == 0x15555555)
  {
    handle = gen_callee_00356ddc(gen_str_004af98c);
  }
  handle3 = R8U_P(1);
  if (handle != 0)
  {
    handle3 = R8U_P(R8U_A(handle) << 1);
    handle5 = R8U_P(-4);
    if (R8U_A(handle3) < R8U_A(handle))
      goto label_1;
  }
  handle5 = R8U_P(R8U_A(handle3) * 0xc);
  label_1:
  handle4 = gen_callee_00257c20(handle5, 4);

  entry2 = gen_callee_0043164c(GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_0), object2, R8U_A(handle4));
  if (entry2 != 0)
  {
    entry2->f_0 = object3->f_0;
    gen_callee_002aa214(R8U_P(R8U_A((void *) entry2) + 4), R8U_P(R8U_A((void *) object3) + 4));
    entry2->f_8 = object3->f_8;
  }
  handle7 = gen_callee_0043164c(object2, GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_4), R8U_P(R8U_A((void *) entry2) + 12));
  gen_callee_00431198(GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_0), GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_4), &frame.f_40);
  handle2 = GT_LOAD_P(GenObj_t31_arg2_1799ec, object->f_0);
  if (handle2 != 0)
  {
    gen_callee_00257c54(handle2, ((object->f_8 - R8U_A(handle2)) >> 2) << 2, 4);
  }
  object->f_8 = R8U_P(R8U_A(handle4) + R8U_A(handle5));
  GT_STORE_P(object->f_4 , handle7);
  GT_STORE_P(object->f_0 , (void *) handle4);
  return;
}
