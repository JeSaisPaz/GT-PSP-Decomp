/* GT PSP EBOOT 0x002d96fc - leaf helper */
#include "p2r9g_b11_00.h"
s32 p2r9g_p2r9g_b11_00_002d96fc(Arg0Object_e681f5 *object, void *value2, s32 *object3, s32 *object4)
{
  u8 *aux_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  s32 amount;
  amount = object->s32_0;
  if (amount != 0)
  {
    delta = object->s32_8 + (-1);
    stride = 0;
    if ((-1) < delta)
    {
      distance = delta;
      do
      {
        offset = stride + (delta >> 1);
        delta = *((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_c)) + (offset * 4)));
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (amount + delta));
        if (delta == 0)
        {
          aux_ptr = (void *) gen_arru8_0048ce14;
        }
        delta = FUN_aae9_00331fd8(aux_ptr, value2);
        if (delta < 1)
        {
          stride = offset + 1;
          if ((-1) < delta)
          {
            *object3 = offset;
            return object->s32_10;
          }
        }
        else
        {
          distance = offset + (-1);
        }
        delta = distance - stride;
      }
      while (stride <= distance);
    }
    if (((-1) < object->s32_4) && ((*object4) < 0))
    {
      *object4 = object->s32_4;
    }
  }
  return 0;
}
