/* GT PSP EBOOT 0x00445038 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00445038(s16 *object, s16 *object2, GenObj_t31_arg2_9bbca5 *object3)
{
  GenFrame_00445038 frame;
  u32 offset;
  s16 word;
  s32 offset2;
  s16 *handle;
  s32 offset3;
  s32 *handle2;
  s32 word2;
  word2 = object3->f_0;
  handle2 = GT_LOAD_P(void, object3->f_4);
  if ((R8U_A(object2) != R8U_A(object)) && ((handle = R8U_P(R8U_A((void *) object) + 2), R8U_A(handle) != R8U_A(object2))))
  {
    offset3 = word2 * 4;
    do
    {
      word = *handle;
      offset2 = *handle2;
      offset = (((s32) R8U_A(handle)) - ((s32) R8U_A(object))) & 0xfffffffe;
      if ((*((float *) R8U_P(R8U_P(((offset2 + (word * 0xf0)) + offset3) + 0x98)))) < (*((float *) R8U_P(R8U_P(((offset2 + ((*object) * 0xf0)) + offset3) + 0x98)))))
      {
        gen_callee5_00375bac(((s32) R8U_A(handle)) + (2 - offset), object, offset);
        *object = word;
      }
      else
      {
        frame.f_40 = word2;
        GT_STORE_P(frame.f_3c , handle2);
        gen_callee_00444fc4(handle, (s32) word, &frame.f_40);
      }
      handle = R8U_P(R8U_A((void *) handle) + 2);
    }
    while (R8U_A(object2) != R8U_A(handle));
  }
  return;
}
