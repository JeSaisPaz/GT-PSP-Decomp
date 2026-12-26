/* GT PSP EBOOT 0x00382598 - leaf helper */
#include "p2r9g_b14_00.h"
s32 *fn_str_basic_string_append_00382598(s32 *object, u32 value2, s8 value3)
{
  u32 state;
  u8 *cursor;
  u8 *scan_ptr;
  void *aux_ptr;
  if (value2 != 0)
  {
    scan_ptr = (u8 *) ((__INTPTR_TYPE__) (*object));
    cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (scan_ptr + (-0xc))));
    if (((u32) (0x3ffffffcU - ((s32) ((__INTPTR_TYPE__) cursor)))) < value2)
    {
      state = FUN_73c9_00356ddc(gen_str_00493c00);
    }
    else
    {
      state = *((u32 *) (scan_ptr + (-8)));
    }
    aux_ptr = value2 + cursor;
    if ((state < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (scan_ptr + (-4))))))
    {
      FUN_003824ec(object, (u32) ((__UINTPTR_TYPE__) aux_ptr));
      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (*object));
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (scan_ptr + (-0xc))));
    }
    else
    {
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (scan_ptr + (-0xc))));
    }
    if (value2 == 1)
    {
      *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) scan_ptr + (u32) (__UINTPTR_TYPE__) cursor)))) = value3;
    }
    else
    {
      FUN_00332018((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) scan_ptr + (u32) (__UINTPTR_TYPE__) cursor))), (s32) value3, value2);
    }
    cursor = (u8 *) ((__INTPTR_TYPE__) (*object));
    *((u32 *) (cursor + (-4))) = 0;
    GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), aux_ptr);
    *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) aux_ptr))) = gen_u8_004b3430;
  }
  return object;
}
