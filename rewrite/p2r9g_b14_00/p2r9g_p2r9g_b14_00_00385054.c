/* GT PSP EBOOT 0x00385054 - leaf helper */
#include "p2r9g_b14_00.h"
s32 *p2r9g_p2r9g_b14_00_00385054(s32 *object, Arg1Object_9eba0d *object2)
{
  s32 offset;
  u8 *cursor;
  u8 *aux_ptr;
  u8 *temp_ptr;
  void *call_ptr;
  void *scan_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
  scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (aux_ptr + (-0xc))));
  if (scan_ptr != 0)
  {
    cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
    call_ptr = scan_ptr + (*((s32 *) (cursor + (-0xc))));
    if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) call_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
    {
      FUN_b3b3_003824ec(object, call_ptr);
      aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
      offset = *((s32 *) (cursor + (-0xc)));
    }
    else
    {
      offset = *((s32 *) (cursor + (-0xc)));
    }
    if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      *(cursor + offset) = *aux_ptr;
    }
    else
    {
      FUN_00375a88(cursor + offset, aux_ptr, scan_ptr);
    }
    scan_ptr = (void *) ((__INTPTR_TYPE__) (*object));
    *((u32 *) (scan_ptr + (-4))) = 0;
    GT_STORE_P(*((GT_PTR32(void) *) (scan_ptr + (-0xc))), call_ptr);
    *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))) = gen_u8_004b3430;
  }
  return object;
}
