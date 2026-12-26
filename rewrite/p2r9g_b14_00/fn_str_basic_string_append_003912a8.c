/* GT PSP EBOOT 0x003912a8 - leaf helper */
#include "p2r9g_b14_00.h"
Arg0Object_682b06 *fn_str_basic_string_append_003912a8(Arg0Object_682b06 *object, u8 *object2, u32 value3)
{
  u8 *cursor;
  u8 *scan_ptr;
  s32 offset;
  u32 delta;
  u64 result;
  if (value3 != 0)
  {
    cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
    offset = *((s32 *) (cursor + (-0xc)));
    delta = value3;
    if ((0x3ffffffcU - offset) < value3)
    {
      result = FUN_73c9_00356ddc(gen_str_0049b710);
    }
    else
    {
      result = (((u64) ((__UINTPTR_TYPE__) cursor)) << 32) | ((u32) (*((u32 *) (cursor + (-8)))));
    }
    scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((u64) result) >> 0x20));
    delta = delta + offset;
    if ((((u32) result) < delta) || (0 < (*((s32 *) (scan_ptr + (-4))))))
    {
      if ((object2 < scan_ptr) || ((scan_ptr + offset) < object2))
      {
        FUN_003911fc(object, delta);
        scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      }
      else
      {
        cursor = (u8 *) ((__INTPTR_TYPE__) (object2 - scan_ptr));
        FUN_003911fc(object, delta);
        scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
        object2 = ((u32) ((__UINTPTR_TYPE__) scan_ptr)) + cursor;
      }
    }
    if (value3 == 1)
    {
      scan_ptr[*((s32 *) (scan_ptr + (-0xc)))] = *object2;
    }
    else
    {
      FUN_c4f7_00375a88(scan_ptr + (*((s32 *) (scan_ptr + (-0xc)))), object2, value3);
    }
    cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
    *((u32 *) (cursor + (-4))) = 0;
    *((u32 *) (cursor + (-0xc))) = delta;
    *(cursor + delta) = gen_u8_004bb760;
  }
  return object;
}
