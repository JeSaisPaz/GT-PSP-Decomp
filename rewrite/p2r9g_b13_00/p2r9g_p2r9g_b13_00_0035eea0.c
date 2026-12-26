/* GT PSP EBOOT 0x0035eea0 - leaf helper */
#include "p2r9g_b13_00.h"
u32 p2r9g_p2r9g_b13_00_0035eea0(Arg0Object_bb4499 *value, s32 value2, Arg2Object_9eba0d *object3, Arg3Object_9266ff *value4, s32 *object5)
{
  u32 result;
  s32 offset;
  u32 word;
  s32 delta;
  s32 distance;
  Arg2Object_9eba0d *object_ptr;
  s32 state;
  if ((((void *) object3) != object5) || ((word = 6, value->s32_4 != value4->s32_4)))
  {
    state = value->s32_c;
    distance = 0;
    object_ptr = (void *) (((u8 *) (((void *) value) + (state * 8))) + 8);
    delta = state;
    if (state != 0)
    {
      do
      {
        delta = delta + (-1);
        word = *((u32 *) (((u8 *) (((void *) value) + (delta * 8))) + 0x14));
        distance = distance + 1;
        if ((word & 2) != 0)
        {
          offset = ((s32) word) >> 8;
          if ((word & 1) != 0)
          {
            if (value2 == (-3))
              goto label_1;
            offset = *((s32 *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + offset));
          }
          result = GT_LOAD_FN(Vcall_0035eea0_1, GT_LOAD_P(Vtable_0035eea0_obj1, ((LocalView_p2r9g_b13_00_0035eea0_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object_ptr->voidptr_0), value2, ((s32) ((__INTPTR_TYPE__) object3)) + offset, value4, object5);
          if (3 < ((s32) result))
          {
            if ((word & 1) == 0)
            {
              return result;
            }
            return result | 1;
          }
        }
        label_1:
        object_ptr = ((void *) object_ptr) + (-8);

      }
      while (state != distance);
    }
    word = 1;
  }
  return word;
}
