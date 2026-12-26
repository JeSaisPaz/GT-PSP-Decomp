/* GT PSP EBOOT 0x0042856c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_vector_m_fill_insert_0042856c(GenObj_t31_arg0_76c4d7 *object, s32 value2, u32 value3, GenObj_t31_arg3_fc5cb8 *value4)
{
  GenFrame_0042856c frame;
  u32 *handle;
  void *handle2;
  u8 *handle3;
  u8 *handle4;
  s32 offset;
  void *handle5;
  u32 *handle6;
  u32 *handle7;
  frame.f_40[0] = value3;
  if (value3 != 0)
  {
    if (((u32) (((s32) ((u32) ((object->f_8 - object->f_4) >> 2) * 0xaaaaaaabu)))) < value3)
    {
      handle4 = R8U_P((object->f_4 - object->f_0) >> 2);
      handle5 = R8U_P(R8U_A(handle4) * (-0x55555555));
      frame.f_58 = R8U_A(handle5);
      if (((R8U_A(handle4) * 0x55555555) + 0x15555555U) < value3)
      {
        gen_callee3_00356ddc(gen_str_004ade84);
      }
      handle = frame.f_40;
      if (value3 <= R8U_A(handle5))
      {
        handle = &frame.f_58;
      }
      handle4 = R8U_P(-4);
      if (R8U_A(handle5) <= (R8U_A(handle5) + (*handle)))
      {
        handle4 = R8U_P((R8U_A(handle5) + (*handle)) * 0xc);
      }
      handle2 = gen_callee_00257c20(handle4, 4);
      handle3 = gen_callee2_0042776c(R8U_P(object->f_0), value2, handle2, &frame.f_5d);
      gen_callee_004283f0(handle3, R8U_P(frame.f_40[0]), value4, &frame.f_5e);
      handle3 = gen_callee3_0042776c(value2, R8U_P(object->f_4), R8U_P((frame.f_40[0] * 0xc) + R8U_A(handle3)), &frame.f_5f);
      gen_callee_00426e8c(R8U_P(object->f_0), R8U_P(object->f_4));
      offset = object->f_0;
      if (offset != 0)
      {
        gen_callee2_00257c54(offset, ((object->f_8 - offset) >> 2) << 2, 4);
      }
      object->f_8 = R8U_P(R8U_A(handle2) + R8U_A(handle4));
      object->f_4 = handle3;
      object->f_0 = handle2;
    }
    else
    {
      gen_callee_0026572c(frame.f_54, value4);
      frame.f_50 = value4->f_4;
      gen_callee_00272abc(frame.f_4c, R8U_P(R8U_A((void *) value4) + 8));
      handle4 = R8U_P(object->f_4);
      handle2 = R8U_P((R8U_A(handle4) - value2) >> 2);
      if (frame.f_40[0] < ((u32) (R8U_A(handle2) * (-0x55555555))))
      {
        gen_callee_0042846c(R8U_P(R8U_A(handle4) + (frame.f_40[0] * (-0xc))), handle4, handle4, frame.f_5a);
        handle3 = R8U_P(R8U_A(handle4) + (frame.f_40[0] * (-0xc)));
        handle2 = R8U_P(((s32) ((u32) ((R8U_A(handle3) - value2) >> 2) * 0xaaaaaaabu)));
        object->f_4 = object->f_4 + (frame.f_40[0] * 0xc);
        if (0 < R8U_A(handle2))
        {
          handle7 = (void *) R8U_P(R8U_P(R8U_A(handle4) + (-8)));
          handle6 = (void *) R8U_P(R8U_P(R8U_A(handle3) + (-8)));
          offset = 0;
          do
          {
            gen_callee_0026623c(R8U_P(R8U_A(handle4) + (-0xc)), R8U_P(R8U_A(handle3) + (-0xc)));
            *handle7 = *handle6;
            if ((R8U_A(handle4) + (-4)) != (R8U_A(handle3) + (-4)))
            {
              gen_callee_00257ad8(R8U_P(R8U_A(handle4) + (-4)), *((u32 *) R8U_P(R8U_P(R8U_A(handle3) + (-4)))));
            }
            offset = offset + 1;
            handle6 = R8U_P(R8U_A((void *) handle6) + (-12));
            handle7 = R8U_P(R8U_A((void *) handle7) + (-12));
            handle3 = R8U_P(R8U_A(handle3) + (-0xc));
            handle4 = R8U_P(R8U_A(handle4) + (-0xc));
          }
          while (R8U_A(handle2) != offset);
        }
        gen_callee_004284e0(value2, value2 + (frame.f_40[0] * 0xc), frame.f_54);
      }
      else
      {
        gen_callee_004282f0(handle4, R8U_P(frame.f_40[0] + (R8U_A(handle2) * 0x55555555)), frame.f_54, &frame.f_5b);
        handle3 = R8U_P(object->f_4 + ((frame.f_40[0] + (R8U_A(handle2) * 0x55555555)) * 0xc));
        object->f_4 = handle3;
        gen_callee_0042836c(value2, handle4, handle3, &frame.f_5c);
        object->f_4 = R8U_P(object->f_4 + (R8U_A(handle2) * 4));
        gen_callee2_004284e0(value2, handle4, frame.f_54);
      }
      gen_callee_002579ec(frame.f_4c);
      gen_callee_00265d68(frame.f_54);
    }
  }
  return;
}
