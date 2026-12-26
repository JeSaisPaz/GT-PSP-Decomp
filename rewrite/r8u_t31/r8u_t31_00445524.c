/* GT PSP EBOOT 0x00445524 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00445524(s16 *object, s16 *object2, s16 *object3, GenObj_t31_arg3_845a56 *object4)
{
  GenFrame_00445524 frame;
  s16 word;
  s16 *handle;
  s32 offset;
  s32 offset2;
  s32 offset3;
  GenObj_t31_00445524_ptr2 *entry;
  s32 word2;
  offset3 = (((s32) R8U_A(object2)) - ((s32) R8U_A(object))) >> 1;
  word2 = object4->f_0;
  entry = GT_LOAD_P(GenObj_t31_00445524_ptr2, object4->f_4);
  frame.f_58 = word2;
  GT_STORE_P(frame.f_54 , entry);
  GT_STORE_P(frame.f_40 , object3);
  if (1 < offset3)
  {
    offset2 = (offset3 + (-2)) / 2;
    handle = R8U_P(R8U_A((void *) object) + (offset2 * 2));
    offset = 0;
    while (1)
    {
      gen_callee_0044535c(object, offset2 - offset, offset3, (s32) (*handle), &frame.f_58);
      handle = R8U_P(R8U_A((void *) handle) + (-2));
      if (offset2 == offset)
        break;
      offset = offset + 1;
    }

  }
  if (R8U_A(object2) < R8U_A(GT_LOAD_P(void, frame.f_40)))
  {
    handle = object2;
    do
    {
      if ((*((float *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry->f_0)) + ((*handle) * 0xf0)))) + (word2 * 4)))) + 0x98)))) < (*((float *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry->f_0)) + ((*object) * 0xf0)))) + (word2 * 4)))) + 0x98)))))
      {
        word = *handle;
        *handle = *object;
        frame.f_60 = word2;
        GT_STORE_P(frame.f_5c , entry);
        gen_callee_0044535c(object, 0, offset3, (s32) word, &frame.f_60);
      }
      handle = R8U_P(R8U_A((void *) handle) + 2);
    }
    while (R8U_A(handle) < R8U_A(GT_LOAD_P(void, frame.f_40)));
  }
  frame.f_50 = word2;
  GT_STORE_P(frame.f_4c , entry);
  gen_callee_00445480(object, object2, &frame.f_50);
  return;
}
