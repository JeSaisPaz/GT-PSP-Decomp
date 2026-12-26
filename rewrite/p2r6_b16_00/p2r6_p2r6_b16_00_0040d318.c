/* GT PSP EBOOT 0x0040d318 - leaf helper */
#include "p2r6_b16_00.h"
Arg0Object_5146d6 *p2r6_p2r6_b16_00_0040d318(Arg0Object_5146d6 *object, Arg1Object_3af17c *object2)
{
  Frame_0040d318 frame;
  u32 word;
  u32 value;
  s32 data_word;
  LocalView_p2r6_b16_00_0040d318_tmp4 *object_ptr;
  u8 *aux_ptr;
  LocalView_p2r6_b16_00_0040d318_tmp6 *item_ptr;
  LocalView_p2r6_b16_00_0040d318_tmp4 *node_ptr;
  u32 offset;
  u32 delta;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  if (((void *) object2) != object)
  {
    object_ptr = GT_LOAD_P(void, object->voidptr_0);
    node_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d318_tmp4, object2->ptr_4);
    item_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d318_tmp6, object2->ptr_0);
    data_word = (((u8 *) node_ptr) - ((u8 *) item_ptr)) >> 5;
    delta = data_word * (-0x55555555);
    GT_STORE_P(frame.slot_40 , (void *) object2);
    if (((u32) (((s32) ((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) object_ptr)) >> 5) * 0xaaaaaaabu)))) < delta)
    {
      object_ptr = FUN_00257c20(data_word * 0x20, 4);
      FUN_0040cee8(item_ptr, node_ptr, object_ptr, &frame.slot_50);
      FUN_fixc9b04e_003e1c58(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), frame.slot_4d);
      item_ptr = GT_LOAD_P(void, object->voidptr_0);
      if (item_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(item_ptr, ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) item_ptr)) >> 5) << 5, 4);
      }
      GT_STORE_P(object->ptr_8 , ((void *) object_ptr) + (data_word * 0x20));
      GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
    }
    else
    {
      aux_ptr = GT_LOAD_P(void, object->voidptr_4);
      frame.slot_3c = ((s32) ((u32) ((aux_ptr - ((u8 *) object_ptr)) >> 5) * 0xaaaaaaabu));
      if (frame.slot_3c < delta)
      {
        if (0 < ((s32) frame.slot_3c))
        {
          delta = 0;
          word = item_ptr->u32_4;
          while (1)
          {
            value = item_ptr->u32_8;
            raw_word = item_ptr->u32_c;
            field_value = item_ptr->u32_10;
            code_word = item_ptr->u32_14;
            bits = item_ptr->u32_18;
            token = item_ptr->u32_1c;
            object_ptr->u32_4 = word;
            delta = delta + 1;
            object_ptr->u32_8 = value;
            object_ptr->u32_c = raw_word;
            object_ptr->u32_10 = field_value;
            object_ptr->u32_14 = code_word;
            object_ptr->u32_18 = bits;
            object_ptr->u32_1c = token;
            if ((((void *) object_ptr) + 0x20) != (((void *) item_ptr) + 0x20))
            {
              FUN_001601c4(((void *) object_ptr) + 0x20, ((void *) item_ptr) + 0x20);
              object_ptr->u32_30 = item_ptr->u32_30;
            }
            if ((((void *) object_ptr) + 0x40) != ((LocalView_p2r6_b16_00_0040d318_tmp6 *) (((u8 *) item_ptr) + 0x40)))
            {
              FUN_001601c4((LocalView_p2r6_b16_00_0040d318_tmp4 *) (((u8 *) object_ptr) + 0x40), (LocalView_p2r6_b16_00_0040d318_tmp6 *) (((u8 *) item_ptr) + 0x40));
              object_ptr->u32_50 = item_ptr->u32_50;
            }
            if (frame.slot_3c == delta)
              break;
            word = item_ptr->u32_64;
            item_ptr = (LocalView_p2r6_b16_00_0040d318_tmp6 *) (((u8 *) item_ptr) + 0x60);
            object_ptr = (LocalView_p2r6_b16_00_0040d318_tmp4 *) (((u8 *) object_ptr) + 0x60);
          }

          object_ptr = GT_LOAD_P(void, object->voidptr_0);
          aux_ptr = GT_LOAD_P(void, object->voidptr_4);
          item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b16_00_0040d318_tmp4, frame.slot_40)->voidptr_0);
          node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r6_b16_00_0040d318_tmp4, frame.slot_40))[1]);
        }
        FUN_0040cee8((LocalView_p2r6_b16_00_0040d318_tmp6 *) (((u8 *) item_ptr) + ((aux_ptr - ((u8 *) object_ptr)) & 0xffffffe0U)), node_ptr, aux_ptr, &frame.slot_4f);
      }
      else
      {
        offset = 0;
        if (0 < ((s32) delta))
        {
          word = item_ptr->u32_4;
          node_ptr = object_ptr;
          while (1)
          {
            value = item_ptr->u32_8;
            raw_word = item_ptr->u32_c;
            field_value = item_ptr->u32_10;
            code_word = item_ptr->u32_14;
            bits = item_ptr->u32_18;
            token = item_ptr->u32_1c;
            node_ptr->u32_4 = word;
            offset = offset + 1;
            node_ptr->u32_8 = value;
            node_ptr->u32_c = raw_word;
            node_ptr->u32_10 = field_value;
            node_ptr->u32_14 = code_word;
            node_ptr->u32_18 = bits;
            node_ptr->u32_1c = token;
            object_ptr = (LocalView_p2r6_b16_00_0040d318_tmp4 *) (((u8 *) node_ptr) + 0x60);
            if (((void *) (((void *) node_ptr) + 0x20)) != (((void *) item_ptr) + 0x20))
            {
              FUN_001601c4(((void *) node_ptr) + 0x20, ((void *) item_ptr) + 0x20);
              node_ptr->u32_30 = item_ptr->u32_30;
            }
            if (((void *) (((void *) node_ptr) + 0x40)) != (((void *) item_ptr) + 0x40))
            {
              FUN_001601c4(((void *) node_ptr) + 0x40, ((void *) item_ptr) + 0x40);
              node_ptr->u32_50 = item_ptr->u32_50;
            }
            if (delta == offset)
              break;
            word = item_ptr->u32_64;
            item_ptr = ((void *) item_ptr) + 0x60;
            node_ptr = object_ptr;
          }

          aux_ptr = GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_003e19d4(object_ptr, aux_ptr, &frame.slot_4e);
      }
    }
    object->s32_4 = object->s32_0 + (data_word * 0x20);
  }
  return object;
}
