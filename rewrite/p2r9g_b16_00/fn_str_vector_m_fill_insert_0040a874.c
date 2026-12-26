/* GT PSP EBOOT 0x0040a874 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_fill_insert_0040a874(Arg0Object_43a4df *object, s32 value2, void *value3, Arg3Object_31e67e *object4)
{
  Frame_0040a874 frame;
  u32 *aux_ptr;
  void *cursor;
  void *temp_ptr;
  void *call_ptr;
  void *scan_ptr;
  void *walk_ptr;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) value3);
  if (value3 != 0)
  {
    if (((u32) (((s32) ((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))) >> 2) * 0xaaaaaaabu)))) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      call_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object->voidptr_4)) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))) >> 2));
      walk_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) * (-0x55555555)));
      frame.slot_54 = (u32) ((__UINTPTR_TYPE__) walk_ptr);
      if (((((s32) ((__INTPTR_TYPE__) call_ptr)) * 0x55555555) + 0x15555555U) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004a4644);
      }
      aux_ptr = (void *) frame.slot_40;
      if (value3 <= walk_ptr)
      {
        aux_ptr = &frame.slot_54;
      }
      call_ptr = (void *) ((__INTPTR_TYPE__) (-4));
      if (walk_ptr <= (walk_ptr + (*aux_ptr)))
      {
        call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (walk_ptr + (*aux_ptr)))) * 0xc));
      }
      cursor = (void *) FUN_9d48_00257c20(call_ptr, 4);
      temp_ptr = (void *) FUN_0040a0f8(GT_LOAD_P(void, object->voidptr_0), value2, cursor, &frame.slot_5b);
      FUN_fix61c1ca_0040a1ac(temp_ptr, ((u32 *) frame.slot_40)[0], object4, &frame.slot_5c);
      temp_ptr = (void *) FUN_8470_0040a0f8(value2, GT_LOAD_P(void, object->voidptr_4), (void *) (((u8 *) temp_ptr) + (((u32 *) frame.slot_40)[0] * 0xc)), &frame.slot_5d);
      FUN_00409c90(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), &frame.slot_5e);
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      if (scan_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(scan_ptr, (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - ((u8 *) scan_ptr)))))) >> 2) << 2, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) call_ptr)) + cursor));
      GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
      GT_STORE_P(object->ptr_0 , (void *) cursor);
    }
    else
    {
      frame.slot_50 = 0;
      walk_ptr = (void *) ((__INTPTR_TYPE__) ((object4->s32_4 - object4->s32_0) & 0xffffffe0));
      frame.slot_4c = 0;
      frame.slot_48 = 0;
      frame.slot_50 = fn_str_pdi_ablock_0ed3_00331840(0x10, walk_ptr);
      frame.slot_48 = (s32) ((__INTPTR_TYPE__) (frame.slot_50 + walk_ptr));
      frame.slot_4c = frame.slot_50;
      frame.slot_4c = FUN_c254_004097f8(object4->s32_0, object4->s32_4, frame.slot_50, &frame.slot_5f);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - value2)))) >> 2));
      if (((u32) ((u32 *) frame.slot_40)[0]) < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x55555555))))
      {
        FUN_0040a054((void *) (((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_40)[0] * (-0xc)))), call_ptr, call_ptr, frame.slot_58);
        temp_ptr = ((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_40)[0] * (-0xc)));
        cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) - value2)))) >> 2) * 0xaaaaaaabu))));
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_40)[0] * 0xc)));
        if (cursor != 0)
        {
          scan_ptr = 0;
          do
          {
            call_ptr = ((u8 *) call_ptr) + (-0xc);
            temp_ptr = ((u8 *) temp_ptr) + (-0xc);
            if (call_ptr != temp_ptr)
            {
              FUN_0040a654(call_ptr, temp_ptr);
            }
            scan_ptr = scan_ptr + 1;
          }
          while (cursor != scan_ptr);
        }
        FUN_0040a814(value2, value2 + (((u32 *) frame.slot_40)[0] * 0xc), &frame.slot_50);
      }
      else
      {
        FUN_fix61c1ca_0040a30c(call_ptr, ((u32 *) frame.slot_40)[0] + (((s32) ((__INTPTR_TYPE__) cursor)) * 0x55555555), &frame.slot_50, &frame.slot_59);
        temp_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + ((((u32 *) frame.slot_40)[0] + (((s32) ((__INTPTR_TYPE__) cursor)) * 0x55555555)) * 0xc);
        GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
        FUN_0040a258(value2, call_ptr, temp_ptr, &frame.slot_5a);
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 4)));
        FUN_f34c_0040a814(value2, call_ptr, &frame.slot_50);
      }
      FUN_5f3d_003e1888(frame.slot_50, frame.slot_4c, &frame.slot_60);
      if (frame.slot_50 != 0)
      {
        FUN_af41_00331254((s32) frame.slot_50);
      }
    }
  }
  return;
}
