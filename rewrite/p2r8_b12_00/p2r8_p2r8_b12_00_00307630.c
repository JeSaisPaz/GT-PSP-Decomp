/* GT PSP EBOOT 0x00307630 - leaf helper */
#include "p2r8_b12_00.h"
void p2r8_p2r8_b12_00_00307630(Arg0Object_1ec320 *object)
{
  LocalView_p2r8_b12_00_00307630_tmp *object_ptr;
  u32 word;
  s32 offset;
  object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00307630_tmp, object->ptr_0);
  if ((object_ptr != 0) || (GT_LOAD_P(LocalView_p2r8_b12_00_00307630_tmp, object->ptr_4) != 0))
  {
    offset = 0;
    if (GT_LOAD_FN(Vcall_00307630_1, object->ptr_18) == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00307630_tmp, object->ptr_4);
    }
    else
    {
      while (1)
      {
        if (object_ptr == 0)
        {
          word = GT_LOAD_P(LocalView_p2r8_b12_00_00307630_tmp, object->ptr_4)->u32_c;
          word = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
        }
        else
        {
          word = object_ptr->u32_c;
        }
        if (((s32) word) <= offset)
          break;
        GT_LOAD_FN(Vcall_00307630_1, object->ptr_18)(object, offset);
        object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00307630_tmp, object->ptr_0);
        offset = offset + 1;
      }

      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00307630_tmp, object->ptr_4);
    }
    if (object_ptr != 0)
    {
      GT_STORE_P(object->ptr_4 , 0);
      FUN_0030759c(object_ptr);
      FUN_1eba_00331254(object_ptr);
      return;
    }
  }
  return;
}
