/* GT PSP EBOOT 0x002cfd7c - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002cfd7c(Arg0Object_c64344 *value)
{
  void *cursor;
  s32 offset;
  s32 *aux_ptr;
  s32 delta;
  u32 distance;
  void *scan_ptr;
  scan_ptr = ((u8 *) value) - value->s32_4;
  GT_STORE_P(value->ptr_4 , (void *) ((void *) value));
  if (scan_ptr != 0)
  {
    if (value->s32_14 != 0)
    {
      GT_STORE_P(value->ptr_14 , (void *) (scan_ptr + value->s32_14));
    }
    if (value->s32_10 == 0)
    {
      cursor = (void *) GT_LOAD_P(void, value->voidptr_1c);
    }
    else
    {
      distance = 0;
      cursor = 0;
      do
      {
        distance = distance + 1;
        FUN_002cfcfc(((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_14))) + cursor, scan_ptr);
        cursor = cursor + 0x30;
      }
      while (distance < value->u32_10);
      cursor = (void *) GT_LOAD_P(void, value->voidptr_1c);
    }
    if (cursor != 0)
    {
      GT_STORE_P(value->ptr_1c , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) cursor))));
    }
    if (value->s32_18 != 0)
    {
      distance = 0;
      cursor = (void *) GT_LOAD_P(void, value->voidptr_1c);
      while (1)
      {
        delta = distance * 4;
        aux_ptr = cursor + delta;
        offset = *aux_ptr;
        distance = distance + 1;
        if (offset != 0)
        {
          *aux_ptr = (s32) ((__INTPTR_TYPE__) (scan_ptr + offset));
          cursor = (void *) GT_LOAD_P(void, value->voidptr_1c);
        }
        FUN_002cfcdc(*((u32 *) (cursor + delta)), scan_ptr);
        if (value->u32_18 <= distance)
          break;
        cursor = (void *) GT_LOAD_P(void, value->voidptr_1c);
      }

    }
  }
  return;
}
