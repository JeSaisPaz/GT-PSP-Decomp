/* GT PSP EBOOT 0x0026d11c - leaf helper */
#include "p2r9g_b09_00.h"
void *p2r9g_p2r9g_b09_00_0026d11c(Arg0Object_159dce *value, s32 value2, void *value3)
{
  u8 word;
  void *cursor;
  u8 *aux_ptr;
  u8 *scan_ptr;
  LocalView_p2r9g_b09_00_0026d11c_ptr2 *object_ptr;
  cursor = (void *) FUN_0026d064(value);
  if (cursor == 0)
  {
    if (value3 == 0)
    {
      cursor = 0;
    }
    else
    {
      scan_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
      cursor = 0;
      if (GT_LOAD_P(void, value->voidptr_18) == scan_ptr)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0026d11c_ptr2, value->ptr_14);
        cursor = 0;
      }
      else
      {
        do
        {
          word = *(scan_ptr + (-1));
          aux_ptr = value2 + cursor;
          cursor = cursor + 1;
          GT_STORE_P(value->ptr_1c , (void *) (scan_ptr + (-1)));
          *aux_ptr = word;
          if (value3 == cursor)
          {
            return cursor;
          }
          scan_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
        }
        while (((void *) scan_ptr) != GT_LOAD_P(void, value->voidptr_18));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0026d11c_ptr2, value->ptr_14);
      }
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ac9f4);
        scan_ptr = 0;
      }
      else
      {
        (void) scan_ptr;
      }
      scan_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0026d11c_1, GT_LOAD_P(Vtable_0026d11c_ptr2, object_ptr->ptr_0)->ptr_110)(object_ptr, value2 + cursor, ((u8 *) value3) - ((u8 *) cursor)));
      cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) scan_ptr));
    }
  }
  else
  {
    cursor = 0;
  }
  return cursor;
}
