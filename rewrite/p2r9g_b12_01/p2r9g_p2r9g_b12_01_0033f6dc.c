/* GT PSP EBOOT 0x0033f6dc - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_0033f6dc(Arg0Object_78ca35 *object, u32 value2, u32 value3, Arg3Object_9daa48 *value4, s32 value5)
{
  s32 *aux_ptr;
  s16 result;
  s32 *temp_ptr;
  LocalView_p2r9g_b12_01_0033f6dc_ptr3 *object_ptr;
  s32 index;
  s32 *cursor;
  LocalView_p2r9g_b12_01_0033f6dc_ptr5 *item_ptr;
  (void) value2;
  (void) value3;
  if ((value5 == 0xc) && ((cursor = ((void *) object) + 0x454, value4->u8_a != '\0')))
  {
    if (object->s32_8d4 != 0)
    {
      index = 0;
      temp_ptr = cursor;
      object_ptr = (void *) cursor;
      do
      {
        aux_ptr = (s32 *) (((u8 *) temp_ptr) + 1024);
        temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
        if ((((s8) (*aux_ptr)) != '\0') && (((s32) value4->s16_8) == object_ptr->s32_200))
        {
          if (index < 0)
          {
            return;
          }
          if (((u32 *) ((__INTPTR_TYPE__) cursor[index])) == 0)
          {
            return;
          }
          item_ptr = (void *) (GT_LOAD_P(s16, *((GT_PTR32(s16) *) ((__INTPTR_TYPE__) cursor[index]))));
          if (item_ptr == 0)
          {
            return;
          }
          result = GT_LOAD_FN(Vcall_0033f6dc_1, GT_LOAD_P(Vtable_0033f6dc_object, object->ptr_0)->ptr_90)(object, 0, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x8d4))), *((s16 *) (((void *) value4) + 0x8)), gt_u32_from_ptr(((void *) object) + 0x454));
          item_ptr->s16_16 = result;
          FUN_0033f554(object, (s32) item_ptr->s16_0, (s32) result);
          return;
        }
        index = index + 1;
        object_ptr = ((void *) object_ptr) + 4;
      }
      while (object->s32_8d4 != index);
    }
  }
  return;
}
