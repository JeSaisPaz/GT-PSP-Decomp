/* GT PSP EBOOT 0x0035ea04 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035ea04(void *value, u32 value2, Arg2Object_bfb010 *object3, Arg3Object_41c802 *object4)
{
  u8 *object3_bytes = (u8 *) object3;
  Frame_0035ea04 frame;
  s32 offset;
  u32 state;
  LocalView_p2_b13_00_0035ea04_tmp3 *object_ptr;
  LocalView_p2_b13_00_0035ea04_ptr *item_ptr;
  s32 delta;
  u32 word;
  s32 status;
  GT_STORE_P(frame.slot_40 , value);
  frame.slot_3c = value2;
  offset = FUN_8bde_0035e884(value, value2, object3, object4);
  if (offset != 0)
  {
    return (u8) (1);
  }
  word = object4->s32_8;
  if ((word & 0x10) != 0)
  {
    word = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_ptr, frame.slot_40)->u32_8;
  }
  delta = 0;
  status = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_ptr, frame.slot_40)->s32_c;
  item_ptr = (void *) ((((u8 *) GT_LOAD_P(LocalView_p2_b13_00_0035ea04_ptr, frame.slot_40)) + ((status * 8))) + 8);
  offset = status;
  if (status != 0)
  {
    do
    {
      offset = offset + (-1);
      frame.slot_50 = 0;
      state = *((u32 *) ((((u8 *) GT_LOAD_P(LocalView_p2_b13_00_0035ea04_ptr, frame.slot_40)) + ((offset * 8))) + 20));
      frame.slot_4c = 0;
      GT_STORE_P(frame.slot_44 , 0);
      if ((((s32) (state << 0x1e)) < 0) || ((word & 1) != 0))
      {
        object_ptr = 0;
        if ((object3 != 0) && ((object_ptr = (LocalView_p2_b13_00_0035ea04_tmp3 *) (object3_bytes + (((s32) state) >> 8)), (state & 1) != 0)))
        {
          object_ptr = (LocalView_p2_b13_00_0035ea04_tmp3 *) (object3_bytes + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, object3->ptr_0)) + (((s32) state) >> 8)))));
        }
        frame.slot_48 = word;
        object_ptr = (void *) GT_LOAD_FN(Vcall_0035ea04_1, GT_LOAD_P(Vtable_0035ea04_obj1, ((LocalView_p2_b13_00_0035ea04_obj1 *) GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, item_ptr->ptr_0))->ptr_0)->ptr_18)((void *) GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, item_ptr->ptr_0), frame.slot_3c, object_ptr, &frame.slot_50);
        if (object_ptr != 0)
        {
          if ((GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, frame.slot_44) == ((void *) 8)) && ((state & 1) != 0))
          {
            GT_STORE_P(frame.slot_44 , GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, item_ptr->ptr_0));
          }
          if (((s32) frame.slot_4c) < 4)
          {
            object_ptr = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, object4->ptr_c);
          }
          else
            if (((s32) (state << 0x1e)) < 0)
          {
            object_ptr = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, object4->ptr_c);
          }
          else
          {
            frame.slot_4c = frame.slot_4c & 0xfffffffd;
            object_ptr = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, object4->ptr_c);
          }
          if (object_ptr == 0)
          {
            object4->s32_8 = frame.slot_48;
            object4->s32_0 = frame.slot_50;
            GT_STORE_P(object4->ptr_c , GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, frame.slot_44));
            object4->s32_4 = frame.slot_4c;
            if (((s32) frame.slot_4c) < 4)
            {
              return (u8) (1);
            }
            if ((frame.slot_4c & 2) == 0)
            {
              if ((frame.slot_4c & 1) == 0)
              {
                return (u8) (1);
              }
              state = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_ptr, frame.slot_40)->u32_8 & 2;
            }
            else
            {
              state = GT_LOAD_P(LocalView_p2_b13_00_0035ea04_ptr, frame.slot_40)->u32_8 & 1;
            }
            if (state == 0)
            {
              return (u8) (1);
            }
          }
          else
          {
            if (object4->s32_0 != frame.slot_50)
            {
              object4->s32_4 = 2;
              object4->s32_0 = 0;
              return (u8) (1);
            }
            if (object4->s32_0 == 0)
            {
              if (((GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, frame.slot_44) == ((void *) 8)) || (object_ptr == ((void *) 8))) || (GT_LOAD_P(LocalView_p2_b13_00_0035ea04_tmp3, frame.slot_44)->s32_4 != object_ptr->s32_4))
              {
                object4->s32_4 = 2;
                return (u8) (1);
              }
              state = object4->s32_4;
            }
            else
            {
              state = object4->s32_4;
            }
            object4->s32_4 = state | frame.slot_4c;
          }
        }
      }
      delta = delta + 1;
      item_ptr = ((void *) item_ptr) + (-8);
    }
    while (status != delta);
  }
  return (u8) (object4->s32_4 != 0);
}
