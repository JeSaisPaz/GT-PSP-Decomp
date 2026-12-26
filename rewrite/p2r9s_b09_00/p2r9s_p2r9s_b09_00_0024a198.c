/* GT PSP EBOOT 0x0024a198 - leaf helper */
#include "p2r9s_b09_00.h"
s32 p2r9s_p2r9s_b09_00_0024a198(Arg0Object_5facab *value, s8 *object2)
{
  Frame_0024a198 frame;
  u8 *cursor;
  u32 offset;
  u32 *aux_ptr;
  s32 state;
  s32 status;
  s32 mode;
  void *temp_ptr;
  s32 delta;
  u64 result;
  GT_STORE_P(frame.slot_50[0] , (void *) object2);
  state = FUN_00249f6c(frame.slot_50, &frame.slot_70);
  delta = frame.slot_70;
  if (state != 0)
  {
    do
    {
      status = FUN_00249f6c(frame.slot_50, &frame.slot_6c);
      delta = delta + frame.slot_6c;
      GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->s32_70 = status;
      if ((state == 0x25) || (state == 0x23))
      {
        if (status == 0x42)
        {
          result = FUN_0024a01c(value, frame.slot_50);
          GenStoreLE(&frame.slot_40, 0, 6, (u64) result);
          cursor = frame.slot_56 + 3;
          offset = ((u32) ((__UINTPTR_TYPE__) cursor)) & 3;
          *((u32 *) (cursor + ((s32) (-offset)))) = ((*((u32 *) (cursor + ((s32) (-offset))))) & (((u32) (0xffffffffull << ((offset + 1) * 8))))) | (((u32) result) >> ((3 - offset) * 8));
          offset = ((u32) ((__UINTPTR_TYPE__) frame.slot_56)) & 3;
          aux_ptr = (void *) (frame.slot_56 + ((s32) (-offset)));
          *aux_ptr = ((*aux_ptr) & (((u32) (0xffffffffull >> ((4 - offset) * 8))))) | (((u32) result) << (offset * 8));
          frame.slot_52 = (u32) GenLoadLE(&frame.slot_40, 4, 2);
          state = FUN_00249f6c(frame.slot_50, &frame.slot_6c);
          GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->s32_70 = state;
          delta = delta + frame.slot_6c;
          status = FUN_0024b3cc(GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20), frame.slot_56, value->u8_24);
          if (status != 0)
          {
            return -1;
          }
        }
        else
          if (status < 0x43)
        {
          if (status == 0x25)
          {
            status = FUN_00249f6c(frame.slot_50, &frame.slot_6c);
            GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->s32_70 = status;
            delta = delta + frame.slot_6c;
            temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20);
            result = FUN_0024b5c0(state);
            GenStoreLE(&frame.slot_40, 0, 6, (u64) result);
            cursor = frame.slot_62 + 3;
            offset = ((u32) ((__UINTPTR_TYPE__) cursor)) & 3;
            *((u32 *) (cursor + ((s32) (-offset)))) = ((*((u32 *) (cursor + ((s32) (-offset))))) & (((u32) (0xffffffffull << ((offset + 1) * 8))))) | (((u32) result) >> ((3 - offset) * 8));
            offset = ((u32) ((__UINTPTR_TYPE__) frame.slot_62)) & 3;
            aux_ptr = (void *) (frame.slot_62 + ((s32) (-offset)));
            *aux_ptr = ((*aux_ptr) & (((u32) (0xffffffffull >> ((4 - offset) * 8))))) | (((u32) result) << (offset * 8));
            frame.slot_5e = (u32) GenLoadLE(&frame.slot_40, 4, 2);
            mode = FUN_0024b3cc(temp_ptr, frame.slot_62, value->u8_24);
            state = status;
            if (mode != 0)
            {
              return -1;
            }
          }
          else
          {
            label_1:
            temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20);

            result = FUN_0024b5c0(state);
            GenStoreLE(frame.slot_68, 0, 6, (u64) result);
            GenStoreLE(&frame.slot_40, 0, 6, (u64) result);
            mode = FUN_0024b3cc(temp_ptr, frame.slot_68, value->u8_24);
            state = status;
            if (mode != 0)
            {
              return -1;
            }
          }
        }
        else
          if (status == 0x43)
        {
          FUN_0024a6f4(GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20), 0, value->u8_24);
          temp_ptr = (void *) FUN_00249fb4(value, frame.slot_50);
          if (value->u8_24 != '\0')
          {
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->ptr_3c , (void *) temp_ptr);
          }
          state = FUN_00249f6c(frame.slot_50, &frame.slot_6c);
          delta = delta + frame.slot_6c;
          GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->s32_70 = state;
        }
        else
        {
          if (status != 0x5b)
            goto label_1;
          if ((*(u8 *) (void *) &GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_2, frame.slot_50[0])->u32_0) == 'C')
          {
            GT_STORE_P(frame.slot_50[0] , (LocalView_p2r9s_b09_00_NestedView_0024a198_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_2, frame.slot_50[0])) + 4));
            FUN_0024a6f4(GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20), 0, value->u8_24);
            temp_ptr = (void *) FUN_00249fb4(value, frame.slot_50);
            if (value->u8_24 != '\0')
            {
              GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->ptr_3c , (void *) temp_ptr);
            }
            GT_STORE_P(frame.slot_50[0] , (LocalView_p2r9s_b09_00_NestedView_0024a198_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_2, frame.slot_50[0])) + 4));
            state = FUN_00249f6c(frame.slot_50, &frame.slot_6c);
            delta = (delta + 2) + frame.slot_6c;
            GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20)->s32_70 = state;
          }
          else
          {
            result = FUN_0024a01c(value, frame.slot_50);
            GenStoreLE(&frame.slot_40, 0, 6, (u64) result);
            cursor = frame.slot_56 + 3;
            offset = ((u32) ((__UINTPTR_TYPE__) cursor)) & 3;
            *((u32 *) (cursor + ((s32) (-offset)))) = ((*((u32 *) (cursor + ((s32) (-offset))))) & (((u32) (0xffffffffull << ((offset + 1) * 8))))) | (((u32) result) >> ((3 - offset) * 8));
            offset = ((u32) ((__UINTPTR_TYPE__) frame.slot_56)) & 3;
            aux_ptr = (void *) (frame.slot_56 + ((s32) (-offset)));
            *aux_ptr = ((*aux_ptr) & (((u32) (0xffffffffull >> ((4 - offset) * 8))))) | (((u32) result) << (offset * 8));
            GT_STORE_P(frame.slot_50[0] , (void *) (GT_LOAD_P(void, frame.slot_50[0]) + 1));
            frame.slot_52 = (u32) GenLoadLE(&frame.slot_40, 4, 2);
            state = FUN_00249f6c(frame.slot_50, &frame.slot_6c);
            *((s32 *) (((LocalView_p2r9s_b09_00_NestedView_0024a198_1 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20) + 0x70)))) = state;
            delta = (delta + 1) + frame.slot_6c;
            status = FUN_0024b3cc(GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20), frame.slot_56, value->u8_24);
            if (status != 0)
            {
              return -1;
            }
          }
        }
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20);
        result = FUN_0024b5c0(state);
        GenStoreLE(frame.slot_5c, 0, 6, (u64) result);
        GenStoreLE(&frame.slot_40, 0, 6, (u64) result);
        mode = FUN_0024b3cc(temp_ptr, frame.slot_5c, value->u8_24);
        state = status;
        if (mode != 0)
        {
          return -1;
        }
      }
    }
    while (state != 0);
  }
  *((u32 *) (((LocalView_p2r9s_b09_00_NestedView_0024a198_1 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b09_00_NestedView_0024a198_1, value->ptr_20) + 0x70)))) = 0;
  return delta;
}
