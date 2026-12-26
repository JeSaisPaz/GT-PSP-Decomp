/* GT PSP EBOOT 0x0044529c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0044529c(s32 value, s32 value2, s32 value3, s16 value4, GenObj_t31_arg4_22dbf7 *object5)
{
  s16 *handle;
  s32 word;
  s32 state;
  s16 *handle2;
  GenObj_t31_0044529c_ptr3 *entry;
  word = object5->f_0;
  entry = GT_LOAD_P(GenObj_t31_0044529c_ptr3, object5->f_4);
  handle2 = (s16 *) R8U_P(R8U_P((value2 * 2) + value));
  if (value3 < value2)
  {
    do
    {
      state = (value2 + (-1)) / 2;
      handle2 = (s16 *) R8U_P(R8U_P((state * 2) + value));
      handle = (s16 *) R8U_P(R8U_P((value2 * 2) + value));
      if ((*((float *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry->f_0)) + (value4 * 0xf0)))) + (word * 4)))) + 0x98)))) <= (*((float *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry->f_0)) + ((*handle2) * 0xf0)))) + (word * 4)))) + 0x98)))))
      {
        handle2 = handle;
        break;
      }
      *handle = *handle2;
      value2 = state;
    }
    while (value3 < state);
  }
  *handle2 = value4;
  return;
}
