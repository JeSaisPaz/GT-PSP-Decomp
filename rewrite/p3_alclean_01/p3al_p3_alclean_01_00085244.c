/* GT PSP EBOOT 0x00085244 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00085244(Arg0Object_def65b *value, Arg1Object_027aee *object2, Arg2Object_e7cd7b *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  Frame_00085244 frame;
  LocalView_p3_alclean_01_00085244_ptr *object_ptr;
  s32 state;
  u32 offset;
  void *cursor;
  LocalView_p3_alclean_01_00085244_ptr2 *item_ptr;
  LocalView_p3_alclean_01_00085244_ptr3 *node_ptr;
  u32 delta;
  LocalView_p3_alclean_01_00085244_ptr4 *record_ptr;
  s32 distance;
  if ((object3 == 0) || (((((s32 *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, object2->ptr_0))[1] - GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, object2->ptr_0)->s32_0) >> 4) == 0))
  {
    FUN_003a5498(&value->s32_c, GT_LOAD_P(void, value->voidptr_c), GT_LOAD_P(void, value->voidptr_10));
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_00085244_3, GT_LOAD_P(Vtable_00085244_object3, object3->ptr_0)->ptr_8)(object3);
    item_ptr = (void *) (&value->s32_c);
    distance = value->s32_10;
    frame.slot_50 = 0;
    frame.slot_4c = 0;
    if (offset < ((u32) ((distance - value->s32_c) >> 3)))
    {
      FUN_e4c3_003a5498(item_ptr, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_c)) + (offset * 8)), GT_LOAD_P(void, value->voidptr_10));
    }
    else
    {
      fn_str_vector_m_fill_insert_003a596c(item_ptr, distance, offset - ((distance - ((s32) item_ptr->s32_0)) >> 3), &frame.slot_50);
    }
    FUN_0008479c(&frame.slot_50);
    if (0 < ((s32) offset))
    {
      delta = 0;
      (void) distance;
      do
      {
        node_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_c)) + (delta * 8));
        item_ptr = (void *) GT_LOAD_FN(Vcall_00085244_4, GT_LOAD_P(Vtable_00085244_object3, object3->ptr_0)->ptr_1c)(object3, delta, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc))));
        distance = -1;
        object_ptr = (void *) GT_LOAD_FN(Vcall_00085244_4, GT_LOAD_P(Vtable_00085244_object3, object3->ptr_0)->ptr_18)(object3, delta, 0);
        if (object_ptr != 0)
        {
          distance = GT_LOAD_FN(Vcall_00085244_5, GT_LOAD_P(Vtable_00085244_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        }
        if (node_ptr->s32_0 == 0)
        {
          label_1:
          if ((item_ptr != 0) && ((-1) < distance))
          {
            object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, object2->ptr_0);
            if (distance < ((object_ptr->s32_4 - ((s32) object_ptr->s32_0)) >> 4))
            {
              GT_LOAD_FN(Vcall_00085244_1, GT_LOAD_P(Vtable_00085244_obj1, ((LocalView_p3_alclean_01_00085244_obj1 *) GT_LOAD_P(void, value->voidptr_18))->ptr_0)->ptr_8)(&frame.slot_48, GT_LOAD_P(void, value->voidptr_18), item_ptr, object_ptr->s32_0 + (distance * 0x10), ((void *) object_ptr) + 0xc);
              object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44);
              GT_STORE_P(frame.slot_40 , (void *) (&node_ptr->s32_4));
              node_ptr->s32_0 = frame.slot_48;
              if (((void *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44)) != GT_LOAD_P(void, node_ptr->voidptr_4))
              {
                if (GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44) != 0)
                {
                  ((u32 *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44))[1] + 1;
                }
                record_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr4, frame.slot_40)->voidptr_0);
                if ((record_ptr != 0) && ((cursor = GT_LOAD_P(void, record_ptr->voidptr_4), GT_STORE_P(record_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
                {
                  GT_LOAD_FN(Vcall_00085244_2, GT_LOAD_P(Vtable_00085244_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f);
                  cursor = GT_LOAD_P(void, record_ptr->voidptr_8);
                  GT_STORE_P(record_ptr->ptr_8 , cursor + (-1));
                  if (cursor == ((void *) 1))
                  {
                    GT_LOAD_FN(Vcall_00085244_2, GT_LOAD_P(Vtable_00085244_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f);
                  }
                }
                GT_STORE_P(GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr4, frame.slot_40)->ptr_0 , (Vtable_00085244_ptr4 *) object_ptr);
              }
              object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44);
              if (GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44) == 0)
              {
                object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
              }
              else
              {
                cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44))[1]);
                GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44))[1], (void *) (cursor + (-1)));
                if (cursor == ((void *) 1))
                {
                  GT_LOAD_FN(Vcall_00085244_2, GT_LOAD_P(Vtable_00085244_obj2, ((LocalView_p3_alclean_01_00085244_obj2 *) GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_00085244_ptr, frame.slot_44), 0, 0, 0, 0, 0, 0.0f, 0.0f);
                  cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
                  GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
                  if (cursor == ((void *) 1))
                  {
                    GT_LOAD_FN(Vcall_00085244_2, GT_LOAD_P(Vtable_00085244_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f);
                    object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
                  }
                  else
                  {
                    object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
                  }
                }
                else
                {
                  object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
                }
              }
              if (object_ptr != 0)
                goto label_2;
            }
          }

        }
        else
        {
          if (item_ptr == 0)
          {
            item_ptr = GT_LOAD_P(void, node_ptr->voidptr_4);
          }
          else
          {
            state = GT_LOAD_FN(Vcall_00085244_5, GT_LOAD_P(Vtable_00085244_ptr2, item_ptr->ptr_0)->ptr_24)(item_ptr);
            if (state == 0)
            {
              object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
              if (object_ptr == 0)
                goto label_1;
              label_2:
              if (item_ptr != 0)
              {
                GT_LOAD_FN(Vcall_00085244_6, GT_LOAD_P(Vtable_00085244_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, object2, item_ptr);
              }

              goto label_3;
            }
            item_ptr = GT_LOAD_P(void, node_ptr->voidptr_4);
          }
          node_ptr->s32_0 = 0;
          node_ptr->s32_4 = 0;
          if ((item_ptr != 0) && ((cursor = GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
          {
            GT_LOAD_FN(Vcall_00085244_2, GT_LOAD_P(Vtable_00085244_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, object2, object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
            cursor = GT_LOAD_P(void, item_ptr->voidptr_8);
            GT_STORE_P(item_ptr->ptr_8 , cursor + (-1));
            if (cursor == ((void *) 1))
            {
              GT_LOAD_FN(Vcall_00085244_2, GT_LOAD_P(Vtable_00085244_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f);
            }
          }
        }
        label_3:
        delta = delta + 1;

        if (offset == delta)
        {
          return;
        }
        (void) cursor;
      }
      while (1);
    }
  }
  return;
}
