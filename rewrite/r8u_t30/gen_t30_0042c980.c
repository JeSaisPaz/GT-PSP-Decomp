/* GT PSP EBOOT 0x0042c980 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0042c980(s8 *object, s8 *object2, s8 *object3, s8 *object4)
{
  for (; object != object2; object = ((void *) object) + 1)
  {
    if ((*object) == (*object3))
    {
      *object = *object4;
    }
  }

  return;
}
