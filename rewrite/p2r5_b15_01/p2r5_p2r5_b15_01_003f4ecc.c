/* GT PSP EBOOT 0x003f4ecc - leaf helper */
#include "p2r5_b15_01.h"
void p2r5_p2r5_b15_01_003f4ecc(Arg0Object_cb7473 *object, s32 *object2)
{
  Frame_003f4ecc frame;
  s32 word;
  s32 *cursor;
  s32 *scan_ptr;
  s32 offset;
  LocalView_p2r5_b15_01_003f4ecc_ptr3 *object_ptr;
  s32 delta;
  if (((void *) object) != object2)
  {
    object_ptr = ((void *) object) + 8;
    delta = ((u8 *) object_ptr) - ((u8 *) object);
    if (((void *) object_ptr) != object2)
    {
      do
      {
        GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(u8, object_ptr->ptr_0));
        frame.slot_2c = object_ptr->s32_4;
        if ((GT_LOAD_P(LocalView_p2r5_b15_01_NestedView_003f4ecc_1, frame.slot_30)->s32_134 < GT_LOAD_P(LocalView_p2r5_b15_01_NestedView_003f4ecc_1, object->ptr_0)->s32_134) || ((GT_LOAD_P(LocalView_p2r5_b15_01_NestedView_003f4ecc_1, frame.slot_30)->s32_134 <= GT_LOAD_P(LocalView_p2r5_b15_01_NestedView_003f4ecc_1, object->ptr_0)->s32_134) && (frame.slot_2c < object->s32_4)))
        {
          if (0 < (delta >> 3))
          {
            offset = 0;
            cursor = (void *) object_ptr;
            scan_ptr = ((void *) object_ptr) + 8;
            do
            {
              word = cursor[-1];
              offset = offset + 1;
              scan_ptr[-2] = cursor[-2];
              scan_ptr[-1] = word;
              cursor = (s32 *) (((u8 *) cursor) + (-8));
              scan_ptr = (s32 *) (((u8 *) scan_ptr) + (-8));
            }
            while ((delta >> 3) != offset);
          }
          object->s32_4 = frame.slot_2c;
          GT_STORE_P(object->ptr_0 , GT_LOAD_P(LocalView_p2r5_b15_01_NestedView_003f4ecc_1, frame.slot_30));
        }
        else
        {
          FUN_003f4e6c(object_ptr, &frame.slot_30, object_ptr);
        }
        object_ptr = ((void *) object_ptr) + 8;
        delta = delta + 8;
      }
      while (((void *) object2) != object_ptr);
    }
  }
  return;
}
