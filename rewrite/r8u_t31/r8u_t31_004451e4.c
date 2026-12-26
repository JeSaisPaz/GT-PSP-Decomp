/* GT PSP EBOOT 0x004451e4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s16 *r8u_t31_004451e4(s16 *object, s16 *object2, s16 value3, GenObj_t31_arg3_9bbca5 *object4)
{
  s16 word;
  s32 offset;
  s32 offset2;
  s32 *handle;
  float fvalue;
  handle = GT_LOAD_P(void, object4->f_4);
  offset2 = *handle;
  offset = object4->f_0 * 4;
  while (1)
  {
    while (1)
    {
      word = *object;
      fvalue = *((float *) R8U_P(R8U_P((((value3 * 0xf0) + offset2) + offset) + 0x98)));
      if (fvalue <= (*((float *) R8U_P(R8U_P(((offset2 + (word * 0xf0)) + offset) + 0x98)))))
        break;
      object = R8U_P(R8U_A((void *) object) + 2);
    }

    do
    {
      object2 = R8U_P(R8U_A((void *) object2) + (-2));
    }
    while (fvalue < (*((float *) R8U_P(R8U_P(((offset2 + ((*object2) * 0xf0)) + offset) + 0x98)))));
    if (R8U_A(object2) <= R8U_A(object))
      break;
    *object = *object2;
    object = R8U_P(R8U_A((void *) object) + 2);
    *object2 = word;
    offset2 = *handle;
  }

  return object;
}
