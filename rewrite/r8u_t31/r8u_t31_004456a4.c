/* GT PSP EBOOT 0x004456a4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_004456a4(s16 *object, void *value2, s32 value3, GenObj_t31_arg3_9bbca5 *object4)
{
  GenFrame_004456a4 frame;
  void *handle;
  s16 *handle2;
  s16 *handle3;
  void *handle4;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 *handle5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  handle = R8U_P((R8U_A((void *) value2) - ((s32) R8U_A(object))) >> 1);
  handle5 = GT_LOAD_P(void, object4->f_4);
  frame.f_40 = object4->f_0;
  if (0x10 < R8U_A(handle))
  {
    offset2 = frame.f_40 * 4;
    GT_STORE_P(frame.f_3c , handle5);
    if (value3 != 0)
    {
      offset3 = 0;
      handle4 = value2;
      offset = value3;
      do
      {
        handle2 = (s16 *) R8U_P(R8U_P(((R8U_A(handle) - (R8U_A(handle) >> 0x1f)) & 0xfffffffeU) + ((s32) R8U_A(object))));
        handle = R8U_P(*handle5);
        fvalue3 = *((float *) R8U_P(R8U_P(((R8U_A(handle) + ((*object) * 0xf0)) + offset2) + 0x98)));
        fvalue = *((float *) R8U_P(R8U_P(((R8U_A(handle) + ((*handle2) * 0xf0)) + offset2) + 0x98)));
        offset = offset + (-1);
        handle3 = (s16 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-2)));
        if (fvalue3 < fvalue)
        {
          fvalue2 = *((float *) R8U_P(R8U_P(((R8U_A(handle) + ((*((s16 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-2))))) * 0xf0)) + offset2) + 0x98)));
          if (fvalue2 <= fvalue)
          {
            if (fvalue2 <= fvalue3)
            {
              handle = R8U_P((s32) (*object));
              goto label_1;
            }
          }
          else
          {
            handle3 = handle2;
          }
          label_2:
          handle = R8U_P((s32) (*handle3));

        }
        else
        {
          fvalue2 = *((float *) R8U_P(R8U_P(((R8U_A(handle) + ((*((s16 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-2))))) * 0xf0)) + offset2) + 0x98)));
          if (fvalue2 <= fvalue3)
          {
            if (fvalue2 <= fvalue)
            {
              handle3 = handle2;
            }
            else
            {
            }
            goto label_2;
          }
          handle = R8U_P((s32) (*object));
        }
        label_1:
        value2 = gen_callee_004451e4(object, handle4, handle, &frame.f_40);

        r8u_t31_004456a4((void *) value2, handle4, offset, (void *) (&frame.f_40));
        handle = R8U_P((R8U_A((void *) value2) - ((s32) R8U_A(object))) >> 1);
        offset3 = offset3 + 1;
        if (R8U_A(handle) < 0x11)
        {
          return;
        }
        handle4 = value2;
      }
      while (value3 != offset3);
    }
    gen_callee_00445524(object, value2, value2, &frame.f_40);
  }
  return;
}
