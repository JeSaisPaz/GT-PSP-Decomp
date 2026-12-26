/* GT PSP EBOOT 0x00333b44 - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_00333b44(Arg0Object_a577d5 *value)
{
  s16 state;
  LocalView_p2r9g_b12_00_00333b44_tmp *object_ptr;
  void *aux_ptr;
  aux_ptr = 0;
  while (1)
  {
    while (1)
    {
      while (1)
      {
        object_ptr = (void *) GT_LOAD_P(Arg0Object_a577d5, value->ptr_4);
        if (object_ptr == 0)
        {
          return aux_ptr;
        }
        state = ((u16) object_ptr->s16_8);
        if (state != 2)
          break;
        object_ptr = (LocalView_p2r9g_b12_00_00333b44_tmp *) ((__INTPTR_TYPE__) p2r9g_p2r9g_b12_00_00333b44(((void *) object_ptr) + 0x14));
        aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr));
        value = (Arg0Object_a577d5 *) (((u8 *) GT_LOAD_P(Arg0Object_a577d5, value->ptr_4)) + 0x1c);
      }

      if ((state != 3) && (state != 4))
        break;
      object_ptr = (LocalView_p2r9g_b12_00_00333b44_tmp *) ((__INTPTR_TYPE__) p2r9g_p2r9g_b12_00_00333b44(((void *) object_ptr) + 0x14));
      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) ((void *) object_ptr))) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))) + 2));
      value = (Arg0Object_a577d5 *) (((u8 *) GT_LOAD_P(Arg0Object_a577d5, value->ptr_4)) + 0x1c);
    }

    if (state != 1)
      break;
    object_ptr = (LocalView_p2r9g_b12_00_00333b44_tmp *) ((__INTPTR_TYPE__) p2r9g_p2r9g_b12_00_00333b44(((void *) object_ptr) + 0x14));
    aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) ((void *) object_ptr))) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))) + 1));
    value = (Arg0Object_a577d5 *) (((u8 *) GT_LOAD_P(Arg0Object_a577d5, value->ptr_4)) + 0x1c);
  }

  return aux_ptr;
}
