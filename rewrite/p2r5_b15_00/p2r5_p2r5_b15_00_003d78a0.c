/* GT PSP EBOOT 0x003d78a0 - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d78a0(Arg0Object_3effcb *object, u32 *object2)
{
  u32 offset;
  u32 state;
  u32 status;
  LocalView_p2r5_b15_00_003d78a0_ptr *object_ptr;
  if ((((void *) object) != object2) && (((void *) object2) != (((void *) object) + 8)))
  {
    status = object->u32_c;
    object_ptr = ((void *) object) + 8;
    while (1)
    {
      offset = (((u8 *) object_ptr) - ((u8 *) object)) & 0xfffffff8;
      state = object_ptr->u32_0;
      if ((((s32) status) < ((s32) object->u32_4)) || ((object->u32_4 == status) && (state < object->u32_0)))
      {
        FUN_2cf2_00375bac(((u8 *) object_ptr) + ((s32) (8 - offset)), object, offset);
        object->u32_0 = state;
        object->u32_4 = status;
      }
      else
      {
        FUN_003d752c(object_ptr, object, state, status);
      }
      if (((void *) object2) == (((void *) object_ptr) + 8))
        break;
      status = object_ptr->u32_c;
      object_ptr = ((void *) object_ptr) + 8;
    }

  }
  return;
}
