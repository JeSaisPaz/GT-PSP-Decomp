/* GT PSP EBOOT 0x0033abfc - leaf helper */
#include "p2r4_b12_00.h"
void gen_p2r4_b12_00_0033abfc(Arg0Object_11cb80 *object)
{
  s8 *aux_ptr;
  s32 offset;
  u32 *temp_ptr;
  s32 *call_ptr;
  LocalView_p2r4_b12_00_0033abfc_ptr4 *object_ptr;
  if (object->u32_24 != 0)
  {
    offset = 0;
    temp_ptr = (void *) object;
    if (((u8) object->s8_20) == '\0')
    {
      do
      {
        offset = offset + 1;
        if (((u32) offset) == object->u32_24)
          goto label_1;
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x21);
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + 1);
      }
      while ((*aux_ptr) == '\0');
      if (offset < 0)
        goto label_1;
      offset = offset * 4;
    }
    else
    {
      offset = 0;
    }
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) object) + offset))));
    if (object_ptr != 0)
    {
      offset = object_ptr->s32_0;
      while (1)
      {
        if (offset != 0)
        {
          FUN_caf3_00328e7c(object->u32_2c, offset);
        }
        call_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        FUN_650c_00328e7c(object->u32_2c, object_ptr);
        if (call_ptr == 0)
          break;
        offset = *call_ptr;
        object_ptr = (void *) call_ptr;
      }

    }
  }
  label_1:
  object->u32_10 = 0;

  object->u8_20 = 0;
  object->u32_28 = 0;
  object->u32_1c = 0;
  object->u8_23 = 0;
  object->u32_0 = 0;
  object->u32_4 = 0;
  object->u32_8 = 0;
  object->u32_c = 0;
  object->u32_14 = 0;
  object->u32_18 = 0;
  object->u8_21 = 0;
  object->u8_22 = 0;
  return;
}
