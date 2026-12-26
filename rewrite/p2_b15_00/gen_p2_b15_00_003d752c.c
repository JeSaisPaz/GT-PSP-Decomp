/* GT PSP EBOOT 0x003d752c - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003d752c(Arg0Object_cd63f9 *object, u32 value2, u32 value3, u32 value4)
{
  u32 *aux_ptr;
  Arg0Object_cd63f9 *object_ptr;
  u32 state;
  u32 status;
  (void) value2;
  status = ((u32 *) object)[-1];
  state = ((u32 *) object)[-2];
  aux_ptr = ((void *) object) + (-8);
  object_ptr = object;
  if (((s32) value4) < ((s32) status))
  {
    label_1:
    do
    {
      object = (void *) aux_ptr;
      object_ptr->u32_0 = state;
      object_ptr->u32_4 = status;
      status = ((u32 *) object)[-1];
      state = ((u32 *) object)[-2];
      if (((s32) status) <= ((s32) value4))
      {
        if (value4 != status)
        {
          object->u32_0 = value3;
          goto label_2;
        }
        if (state <= value3)
          goto label_3;
      }
      aux_ptr = ((void *) object) + (-8);
      object_ptr = object;
    }
    while (1);

  }
  if (value4 == status)
  {
    if (value3 < state)
      goto label_1;
    object->u32_0 = value3;
  }
  else
  {
    object->u32_0 = value3;
  }
  goto label_2;
  label_3:
  object->u32_0 = value3;

  label_2:
  object->u32_4 = value4;

  return;
}
