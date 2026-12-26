/* GT PSP EBOOT 0x00432358 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00432358(GenObj_t31_arg0_de335a *object, u8 *value2)
{
  GenFrame_00432358 frame;
  void *handle;
  void *handle2;
  u32 *handle3;
  GenObj_t31_00432358_ptr2 *entry;
  u32 *handle4;
  handle2 = R8U_P(R8U_A(value2) - ((s32) R8U_A(object)));
  if (1 < (s32)((u32)(((s32) R8U_A(handle2)) >> 2) * 0xAAAAAAABu))
  {
    entry = (void *) R8U_P(R8U_P(R8U_A(value2) + (-0xc)));
    handle4 = (void *) entry;
    do
    {
      handle2 = R8U_P(R8U_A(handle2) + (-0xc));
      frame.f_44 = entry->f_0;
      handle3 = R8U_P(R8U_A((void *) handle4) + 4);
      gen_callee3_002aa214(frame.f_40, handle3);
      handle4 = R8U_P(R8U_A((void *) handle4) + (-12));
      frame.f_3c = entry->f_8;
      entry->f_0 = object->f_0;
      if (R8U_A(handle3) != R8U_A(&object->f_4))
      {
        gen_callee5_00257ad8(handle3, object->f_4);
      }
      handle = R8U_P((s32)((u32)(((s32) R8U_A(handle2)) >> 2) * 0xAAAAAAABu));
      entry->f_8 = object->f_8;
      frame.f_50 = frame.f_44;
      gen_callee3_002aa214(frame.f_4c, frame.f_40);
      frame.f_48 = frame.f_3c;
      gen_callee_00432114(object, 0, handle, &frame.f_50, handle);
      gen_callee_002579ec(frame.f_4c);
      gen_callee_002579ec(frame.f_40);
      entry = R8U_P(R8U_A((void *) entry) + (-12));
    }
    while (1 < (s32) R8U_A(handle));
  }
  return;
}
