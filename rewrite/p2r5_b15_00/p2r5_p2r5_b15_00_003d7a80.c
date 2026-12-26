/* GT PSP EBOOT 0x003d7a80 - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d7a80(Arg0Object_cd63f9 *object, Arg1Object_5f5451 *object2, u32 *object3, u32 value4)
{
  u32 state;
  u32 status;
  u32 mode;
  LocalView_p2r5_b15_00_003d7a80_ptr *object_ptr;
  FUN_003d7740(object, object2, object3, value4);
  if (((void *) object2) < ((void *) object3))
  {
    status = object2->u32_4;
    object_ptr = (void *) object2;
    while (1)
    {
      mode = object->u32_4;
      state = object_ptr->u32_0;
      if ((((s32) status) < ((s32) mode)) || ((status == mode) && (state < object->u32_0)))
      {
        object_ptr->u32_0 = object->u32_0;
        object_ptr->u32_4 = mode;
        FUN_461b_003d7668(object, 0, (((u8 *) object2) - ((u8 *) object)) >> 3, value4, state, status);
      }
      if (((void *) object3) <= (((void *) object_ptr) + 8))
        break;
      status = object_ptr->u32_c;
      object_ptr = ((void *) object_ptr) + 8;
    }

  }
  FUN_003d79ec(object, object2);
  return;
}
