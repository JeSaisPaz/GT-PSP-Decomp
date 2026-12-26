/* GT PSP EBOOT 0x0043e2ac - leaf helper */
#include "r8u_t20.h"

GT_PTR32(R8uT20Node) *r8u_t20_0043e2ac(GT_PTR32(R8uT20Node) *object, GT_PTR32(R8uT20Node) *end, s32 *object3)
{
  s32 offset;
  s32 index;
  offset = (s32) (end - object);
  if (0 < offset)
  {
    index = offset >> 1;
    do
    {
      offset = (offset - index) + (-1);
      if ((s32) GT_LOAD_P(R8uT20Node, object[index])->f_4 < *object3)
      {
        object = (object + index) + 1;
      }
      else
      {
        offset = index;
      }
      index = offset >> 1;
    }
    while (0 < offset);
  }
  return object;
}
