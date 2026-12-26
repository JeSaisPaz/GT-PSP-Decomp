/* GT PSP EBOOT 0x001b3cf8 - leaf helper */
#include "p2r9g_b06_00.h"
void p2r9g_p2r9g_b06_00_001b3cf8(Arg0Object_a5ea09 *value, u32 value2, s32 value3, s32 value4)
{
  s8 result;
  u8 word;
  LocalView_p2r9g_b06_00_001b3cf8_tmp *object_ptr;
  s8 *aux_ptr;
  s32 offset;
  s32 state;
  if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3cf8_tmp, value->ptr_124) != 0)
  {
    state = value->s32_138;
    object_ptr = (void *) FUN_0031c80c(&value->s32_138);
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) <= ((u32) value4))
    {
      value4 = FUN_192f_0031c80c(&value->s32_138);
    }
    object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b06_00_001b3cf8_tmp, value->ptr_124)->voidptr_f4);
    if (0 < value4)
    {
      offset = 0;
      word = 0;
      if (object_ptr != 0)
      {
        do
        {
          aux_ptr = (s8 *) ((__INTPTR_TYPE__) (value3 + offset));
          if ((object_ptr->u32_e0 & 0x1000) == 0)
          {
            if (offset == state)
            {
              if ((*aux_ptr) != '\0')
              {
                word = 1;
              }
              result = *aux_ptr;
            }
            else
            {
              result = *aux_ptr;
            }
            offset = offset + 1;
            FUN_00164850(object_ptr, result);
          }
          object_ptr = (void *) FUN_00164a38(object_ptr);
        }
        while ((offset < value4) && (object_ptr != 0));
        if (word)
        {
          FUN_001b3c80(value, value2, 0);
          return;
        }
      }
    }
  }
  return;
}
