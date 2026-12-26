/* GT PSP EBOOT 0x0037dd9c - leaf helper */
#include "p2r9s_b13_01.h"
u64 p2r9s_p2r9s_b13_01_0037dd9c(Arg0Object_339e38 *value, s32 *object2)
{
  s32 offset;
  u32 word;
  u32 delta;
  u8 *cursor;
  void *scan_ptr;
  u32 result;
  LocalView_p2r9s_b13_01_0037dd9c_tmp7 *aux_ptr;
  LocalView_p2r9s_b13_01_0037dd9c_tmp7 *object_ptr;
  scan_ptr = ((void *) value) + 0x14;
  cursor = scan_ptr + (value->s32_10 * 4);
  result = *((u32 *) (cursor + (-4)));
  object_ptr = (void *) (cursor - 4);
  offset = FUN_0037d5dc(result);
  *object2 = 0x20 - offset;
  if (offset < 0xb)
  {
    word = 0;
    if (scan_ptr < ((void *) object_ptr))
    {
      word = (*((u32 *) (cursor + (-8)))) >> ((0xbU - offset) & 0x1f);
    }
    return ((((u64) (result >> ((0xbU - offset) & 0x1f))) << 32) | ((u32) (word | (result << ((offset + 0x15U) & 0x1f))))) | 0x3ff0000000000000;
  }
  word = 0;
  if (scan_ptr < ((void *) object_ptr))
  {
    word = *((u32 *) (cursor + (-8)));
    object_ptr = (void *) (cursor - 8);
  }
  if (offset == 0xb)
  {
    return ((((u64) result) << 32) | ((u32) word)) | 0x3ff0000000000000;
  }
  delta = offset - 0xb;
  if (scan_ptr < ((void *) object_ptr))
  {
    object_ptr = (LocalView_p2r9s_b13_01_0037dd9c_tmp7 *) ((__INTPTR_TYPE__) ((((u32 *) object_ptr)[-4] >> ((0x20 - delta) & 0x1f)) | (word << (delta & 0x1f))));
  }
  else
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) (word << (delta & 0x1f)));
  }
  return ((((u64) ((result << (delta & 0x1f)) | (word >> ((0x20 - delta) & 0x1f)))) << 32) | ((u32) ((__UINTPTR_TYPE__) object_ptr))) | 0x3ff0000000000000;
}
