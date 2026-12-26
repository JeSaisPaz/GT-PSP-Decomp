/* GT PSP EBOOT 0x003287e8 - leaf helper */
#include "p2_b12_00.h"
s32 gen_p2_b12_00_003287e8(Arg0Object_ccd620 *value)
{
  s32 state;
  LocalView_p2_b12_00_003287e8_tmp2 *object_ptr;
  s32 offset;
  FUN_00330d40(((void *) value) + 0x58);
  object_ptr = GT_LOAD_P(LocalView_p2_b12_00_003287e8_tmp2, value->ptr_c);
  if (((void *) object_ptr) < GT_LOAD_P(void, value->voidptr_4))
  {
    offset = 0;
  }
  else
  {
    offset = 0;
    if (((void *) object_ptr) < GT_LOAD_P(void, value->voidptr_8))
    {
      state = object_ptr->s32_8;
      while (1)
      {
        if (state == (-1))
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b12_00_003287e8_tmp2, object_ptr->ptr_4);
        }
        else
        {
          offset = offset + ((u32) (object_ptr->s32_c != (-1)));
          object_ptr = GT_LOAD_P(LocalView_p2_b12_00_003287e8_tmp2, object_ptr->ptr_4);
        }
        if ((((void *) object_ptr) < GT_LOAD_P(void, value->voidptr_4)) || (GT_LOAD_P(void, value->voidptr_8) <= ((void *) object_ptr)))
          break;
        state = object_ptr->s32_8;
      }

    }
    else
    {
      offset = 0;
    }
  }
  FUN_00330d80(((void *) value) + 0x58);
  return offset;
}
