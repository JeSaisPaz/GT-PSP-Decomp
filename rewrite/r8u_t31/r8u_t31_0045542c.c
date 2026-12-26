/* GT PSP EBOOT 0x0045542c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s8 *r8u_t31_0045542c(s8 *object, s8 value2, s8 *object3, s32 value4, s8 *object5, s8 *object6)
{
  s8 word;
  s8 *handle;
  s32 offset;
  offset = (s32) (*object3);
  if ((offset < (((s32) R8U_A(object6)) - ((s32) R8U_A(object5)))) && (0 < offset))
  {
    handle = r8u_t31_0045542c(object, (s32) value2, (s8 *) R8U_P(R8U_P(R8U_A((void *) object3) + (value4 != 1))), value4 - ((u32) (value4 != 1)), object5, ((s32) R8U_A(object6)) - offset);
    word = *object3;
    object = R8U_P(R8U_A((void *) handle) + 1);
    *handle = value2;
    object5 = R8U_P(R8U_A((void *) object6) + (-((s32) word)));
  }
  do
  {
    word = *object5;
    object5 = R8U_P(R8U_A((void *) object5) + 1);
    *object = word;
    object = R8U_P(R8U_A((void *) object) + 1);
  }
  while (R8U_A(object5) != R8U_A(object6));
  return object;
}
