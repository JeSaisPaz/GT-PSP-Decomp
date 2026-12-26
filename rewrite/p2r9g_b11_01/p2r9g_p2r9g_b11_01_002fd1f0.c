/* GT PSP EBOOT 0x002fd1f0 - leaf helper */
#include "p2r9g_b11_01.h"
void *p2r9g_p2r9g_b11_01_002fd1f0(Arg0Object_eaf14e *value, Arg1Object_fbac99 *value2, u32 value3, s32 value4, u32 value5, s32 value6, u32 value7)
{
  LocalView_p2r9g_b11_01_002fd1f0_tmp *object_ptr;
  if ((-1) < value->s16_4)
  {
    for (object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd1f0_tmp, value2->ptr_60)) + (value->s16_4 * 0x54)); object_ptr != 0; object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd1f0_tmp, value2->ptr_60)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x54)))
    {
      if (object_ptr->u8_50 == value3)
      {
        if (object_ptr->s8_4c == value4)
        {
          if (object_ptr->u8_4d == value5)
          {
            if (object_ptr->s8_4e == value6)
            {
              if (object_ptr->u8_4f == value7)
              {
                return object_ptr;
              }
              object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_52));
            }
            else
            {
              object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_52));
            }
          }
          else
          {
            object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_52));
          }
        }
        else
        {
          object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_52));
        }
      }
      else
      {
        object_ptr = (LocalView_p2r9g_b11_01_002fd1f0_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_52));
      }
      if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
      {
        return 0;
      }
    }

  }
  return 0;
}
