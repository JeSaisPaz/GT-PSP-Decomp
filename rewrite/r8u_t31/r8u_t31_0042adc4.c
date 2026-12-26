/* GT PSP EBOOT 0x0042adc4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042adc4(u32 *object, u32 *object2, u32 *object3, GenObj_t31_arg3_1b774d *object4)
{
  GenFrame_0042adc4 frame;
  u32 *handle;
  s32 offset;
  s32 offset2;
  s32 offset3;
  offset3 = (((s32) R8U_A(object2)) - ((s32) R8U_A(object))) >> 2;
  if (1 < offset3)
  {
    offset2 = (offset3 + (-2)) / 2;
    handle = R8U_P(R8U_A((void *) object) + (offset2 * 4));
    offset = 0;
    while (1)
    {
      gen_callee_00272abc(frame.f_3c, handle);
      gen_callee_0042ab94(object, offset2 - offset, offset3, frame.f_3c, object4);
      gen_callee_002579ec(frame.f_3c);
      handle = R8U_P(R8U_A((void *) handle) + (-4));
      if (offset2 == offset)
        break;
      offset = offset + 1;
    }

  }
  if (R8U_A(object2) < R8U_A(object3))
  {
    handle = object2;
    do
    {
      offset = GT_LOAD_FN(GenVfn_0042adc4_1, GT_LOAD_P(GenVt_0042adc4_object4, object4->f_0)->f_8)(object4, handle, object);
      if (offset != 0)
      {
        gen_callee_00272abc(frame.f_38, handle);
        if (R8U_A(handle) != R8U_A(object))
        {
          gen_callee_00257ad8(handle, *object);
        }
        gen_callee_00272abc(frame.f_40, frame.f_38);
        gen_callee_0042ab94(object, 0, offset3, frame.f_40, object4);
        gen_callee_002579ec(frame.f_40);
        gen_callee_002579ec(frame.f_38);
      }
      handle = R8U_P(R8U_A((void *) handle) + 4);
    }
    while (R8U_A(handle) < R8U_A(object3));
  }
  gen_callee_0042ace8(object, object2, object4);
  return;
}
