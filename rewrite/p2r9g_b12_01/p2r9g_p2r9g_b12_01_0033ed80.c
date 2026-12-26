/* GT PSP EBOOT 0x0033ed80 - leaf helper */
#include "p2r9g_b12_01.h"
u32 p2r9g_p2r9g_b12_01_0033ed80(Arg0Object_cfd527 *object, s32 value2)
{
  s32 *aux_ptr;
  s16 state;
  s32 *temp_ptr;
  LocalView_p2r9g_b12_01_0033ed80_ptr3 *object_ptr;
  s32 index;
  s32 *cursor;
  u32 word;
  LocalView_p2r9g_b12_01_0033ed80_ptr5 *item_ptr;
  FUN_003304e0(((void *) object) + 0x12c);
  cursor = ((void *) object) + 0x454;
  if (object->s32_8d4 == 0)
  {
    word = 0;
  }
  else
  {
    index = 0;
    temp_ptr = cursor;
    object_ptr = (void *) cursor;
    do
    {
      aux_ptr = (s32 *) (((u8 *) temp_ptr) + 1024);
      temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
      if ((((s8) (*aux_ptr)) != '\0') && (value2 == object_ptr->s32_200))
      {
        if (index < 0)
        {
          word = 0;
        }
        else
        {
          word = 0;
          if ((((u32 *) ((__INTPTR_TYPE__) cursor[index])) != 0) && ((item_ptr = (void *) (GT_LOAD_P(s16, *((GT_PTR32(s16) *) ((__INTPTR_TYPE__) cursor[index])))), item_ptr != 0)))
          {
            state = item_ptr->s16_16;
            index = GT_LOAD_FN(Vcall_0033ed80_1, GT_LOAD_P(Vtable_0033ed80_object, object->ptr_0)->ptr_90)(object, 0, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x8d4))), gt_u32_from_ptr(((void *) object) + 0x454));
            if (state == index)
            {
              word = 1;
              FUN_0033ed10(object, (s32) item_ptr->s16_0);
            }
            else
            {
              word = 0;
            }
          }
        }
        goto label_1;
      }
      index = index + 1;
      object_ptr = ((void *) object_ptr) + 4;
    }
    while (object->s32_8d4 != index);
    word = 0;
  }
  label_1:
  FUN_73c9_0033057c(((void *) object) + 0x12c);

  return word;
}
