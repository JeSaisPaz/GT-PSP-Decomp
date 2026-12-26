/* GT PSP EBOOT 0x0037c668 - leaf helper */
#include "p2r9g_b13_01.h"
s8 *p2r9g_p2r9g_b13_01_0037c668(u32 value, s8 *object2, s32 *object3)
{
  s8 *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b13_01_0037c668_ptr2 *object_ptr;
  s32 offset;
  FUN_0037e3bc();
  object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) GT_LOAD_P(void, gen_ptr_004dd240))));
  if (object_ptr == 0)
    goto label_1;
  if ((*object2) == '=')
  {
    offset = 0;
    label_2:
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);

  }
  else
  {
    if ((*object2) == '\0')
    {
      offset = 0;
      goto label_2;
    }
    offset = 0;
    aux_ptr = object2;
    do
    {
      aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
      offset = offset + 1;
      if ((*aux_ptr) == '=')
        goto label_2;
    }
    while ((*aux_ptr) != '\0');
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
  }
  while (temp_ptr != 0)
  {
    temp_ptr = (void *) FUN_003786bc(temp_ptr, object2, offset);
    if ((temp_ptr == 0) && ((temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0), (*((s8 *) (((u8 *) temp_ptr) + offset))) == '=')))
    {
      *object3 = (((s32) ((__INTPTR_TYPE__) object_ptr)) - (*((s32 *) GT_LOAD_P(void, gen_ptr_004dd240)))) >> 2;
      FUN_0037e3c4(value);
      return ((void *) (((u8 *) temp_ptr) + offset)) + 1;
    }
    object_ptr = ((void *) object_ptr) + 4;
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
  }

  label_1:
  FUN_e041_0037e3c4(value);

  return 0;
}
