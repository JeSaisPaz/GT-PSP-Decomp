/* GT PSP EBOOT 0x0035f00c - leaf helper */
#include "p2r9g_b13_00.h"
u32 p2r9g_p2r9g_b13_00_0035f00c(Arg0Object_9fe1ef *value, void *value2, u32 value3, Arg5Object_9266ff *object4, s32 *object5, Arg5Object_9266ff *value6, s32 *object7, Arg7Object_e1a50b *object8)
{
  Frame_0035f00c frame;
  u8 word;
  u32 data_word;
  s32 offset;
  u32 state;
  u32 status;
  u32 result;
  void *aux_ptr;
  s32 delta;
  if ((object8->s32_10 & 0x10U) != 0)
  {
    object8->s32_10 = value->s32_8;
  }
  if (object5 == object7)
  {
    offset = value->s32_4;
    if (offset == value6->s32_4)
    {
      object8->s32_8 = value3;
      return 0;
    }
  }
  else
  {
    offset = value->s32_4;
  }
  if (offset == object4->s32_4)
  {
    object8->s32_4 = value3;
    GT_STORE_P(object8->ptr_0 , (void *) object5);
    if (((s32) ((__UINTPTR_TYPE__) value2)) < 0)
    {
      if (value2 == ((void *) ((__INTPTR_TYPE__) (-2))))
      {
        object8->s32_c = 1;
      }
      return 0;
    }
    offset = 6;
    if (object7 != (((s32) ((__INTPTR_TYPE__) object5)) + value2))
    {
      offset = 1;
    }
    object8->s32_c = offset;
    return 0;
  }
  offset = value->s32_c;
  frame.slot_44 = 0;
  GT_STORE_P(frame.slot_4c , (void *) (((u8 *) (((void *) value) + (offset * 8))) + 8));
  frame.slot_48 = 0;
  frame.slot_50 = offset;
  frame.slot_40 = value3;
  GT_STORE_P(frame.slot_3c , (void *) object4);
  GT_STORE_P(frame.slot_38 , (void *) object5);
  GT_STORE_P(frame.slot_34 , (void *) value6);
  label_1:
  do
  {
    offset = offset + (-1);
    if (frame.slot_50 == frame.slot_48)
    {
      return frame.slot_44;
    }
    state = *((u32 *) (((u8 *) (((void *) value) + (offset * 8))) + 0x14));
    frame.slot_60 = object8->s32_10;
    GT_STORE_P(frame.slot_70 , 0);
    delta = ((s32) state) >> 8;
    frame.slot_6c = 0;
    frame.slot_68 = 0;
    frame.slot_64 = 0;
    result = frame.slot_40;
    if ((state & 1) != 0)
    {
      result = frame.slot_40 | 1;
      delta = *((s32 *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_0035f00c_1, frame.slot_38)->voidptr_0) + delta));
    }
    if ((state & 2) == 0)
    {
      if (value2 == ((void *) ((__INTPTR_TYPE__) (-2))))
      {
        if ((frame.slot_60 & 3) == 0)
        {
          frame.slot_48 = frame.slot_48 + 1;
          GT_STORE_P(frame.slot_4c , (LocalView_p2r9g_b13_00_NestedView_0035f00c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_0035f00c_1, frame.slot_4c)) + (-8)));
          goto label_1;
        }
        result = result & 0xfffffffd;
      }
      else
      {
        result = result & 0xfffffffd;
      }
    }
    state = GT_LOAD_FN(Vcall_0035f00c_1, GT_LOAD_P(Vtable_0035f00c_obj1, ((LocalView_p2r9g_b13_00_0035f00c_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_0035f00c_1, frame.slot_4c)->voidptr_0))->ptr_0)->ptr_1c)(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_0035f00c_1, frame.slot_4c)->voidptr_0), value2, result, GT_LOAD_P(Arg5Object_9266ff, frame.slot_3c), ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_0035f00c_1, frame.slot_38))) + delta, GT_LOAD_P(Arg5Object_9266ff, frame.slot_34), object7, &frame.slot_70);
    result = frame.slot_64;
    status = object8->s32_8 | frame.slot_68;
    object8->s32_8 = status;
    if ((frame.slot_64 == 6) || (frame.slot_64 == 2))
    {
      object8->s32_c = frame.slot_64;
      GT_STORE_P(object8->ptr_0 , (void *) GT_LOAD_P(void, frame.slot_70));
      object8->s32_4 = frame.slot_6c;
      return state;
    }
    aux_ptr = (void *) GT_LOAD_P(void, object8->voidptr_0);
    if (frame.slot_44 == 0)
    {
      if (aux_ptr != 0)
        goto label_2;
      GT_STORE_P(object8->ptr_0 , (void *) GT_LOAD_P(void, frame.slot_70));
      object8->s32_4 = frame.slot_6c;
      frame.slot_44 = state;
      if (((GT_LOAD_P(void, frame.slot_70) != 0) && (status != 0)) && ((value->u32_8 & 1) == 0))
      {
        return state;
      }
      label_3:
      if (status == 4)
      {
        return frame.slot_44;
      }

    }
    else
      if (aux_ptr == 0)
    {
      data_word = 0;
      label_4:
      if (((data_word & state) == 0) && (((GT_LOAD_P(void, frame.slot_70) != 0) & frame.slot_44) == 0))
      {
        if (status == 4)
        {
          return frame.slot_44;
        }
      }
      else
      {
        label_5:
        state = object8->s32_c;

        if ((((s32) status) < 4) || (((status & 1) != 0) && ((object8->s32_10 & 2U) != 0)))
        {
          if (0 < ((s32) state))
            goto label_6;
          if (((s32) frame.slot_64) < 4)
          {
            label_7:
            if (((s32) ((__UINTPTR_TYPE__) value2)) < 0)
            {
              if (value2 == ((void *) ((__INTPTR_TYPE__) (-2))))
                goto label_8;
              state = GT_LOAD_FN(Vcall_0035f00c_2, GT_LOAD_P(Vtable_0035f00c_obj2, ((LocalView_p2r9g_b13_00_0035f00c_obj2 *) GT_LOAD_P(Arg5Object_9266ff, frame.slot_3c))->ptr_0)->ptr_20)(GT_LOAD_P(Arg5Object_9266ff, frame.slot_3c), value2, aux_ptr, GT_LOAD_P(Arg5Object_9266ff, frame.slot_34), object7);
            }
            else
            {
              state = 6;
              if (object7 != ((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) value2)))))
                goto label_8;
            }

          }
          else
          {
            state = 1;
            if ((frame.slot_64 & 1) != 0)
            {
              if ((value->u32_8 & 2) == 0)
                goto label_6;
              goto label_7;
            }
            label_8:
            state = 1;

          }
          label_6:
          if (0 < ((s32) result))
            goto label_9;

          if ((((s32) state) < 4) || (((state & 1) != 0) && ((value->u32_8 & 2) != 0)))
          {
            if (((s32) ((__UINTPTR_TYPE__) value2)) < 0)
            {
              if (value2 == ((void *) ((__INTPTR_TYPE__) (-2))))
                goto label_10;
              result = GT_LOAD_FN(Vcall_0035f00c_2, GT_LOAD_P(Vtable_0035f00c_obj2, ((LocalView_p2r9g_b13_00_0035f00c_obj2 *) GT_LOAD_P(Arg5Object_9266ff, frame.slot_3c))->ptr_0)->ptr_20)(GT_LOAD_P(Arg5Object_9266ff, frame.slot_3c), value2, GT_LOAD_P(void, frame.slot_70), GT_LOAD_P(Arg5Object_9266ff, frame.slot_34), object7);
            }
            else
            {
              result = 6;
              if (object7 != ((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_70)) + (u32) (__UINTPTR_TYPE__) value2)))))
                goto label_10;
            }
            goto label_9;
          }
          label_10:
          result = 1;

          word = 1;
          if (((s32) (state ^ 1)) < 4)
          {
            status = state & 1;
            goto label_11;
          }
        }
        else
        {
          if (state == 0)
          {
            state = 1;
          }
          if (frame.slot_64 == 0)
            goto label_10;
          label_9:
          status = state & result;

          if (((s32) (state ^ result)) < 4)
          {
            label_11:
            if (3 < ((s32) status))
            {
              object8->s32_c = 2;
              object8->s32_0 = 0;
              return 1;
            }

            status = object8->s32_8;
            frame.slot_44 = 1;
            object8->s32_c = 1;
            object8->s32_0 = 0;
            goto label_3;
          }
          word = ((s32) result) < 4;
        }
        if (!word)
        {
          GT_STORE_P(object8->ptr_0 , (void *) GT_LOAD_P(void, frame.slot_70));
          frame.slot_44 = 0;
          object8->s32_4 = frame.slot_6c;
          state = result;
        }
        object8->s32_c = state;
        if ((state & 2) != 0)
        {
          return 0;
        }
        if ((state & 1) == 0)
        {
          return 0;
        }
        if (object8->s32_8 == 4)
        {
          return frame.slot_44;
        }
      }

    }
    else
    {
      label_2:
      if (GT_LOAD_P(void, frame.slot_70) != aux_ptr)
      {
        data_word = (u32) (aux_ptr != 0);
        if ((aux_ptr == 0) || (GT_LOAD_P(void, frame.slot_70) == 0))
          goto label_4;
        goto label_5;
      }

      object8->s32_4 = object8->s32_4 | frame.slot_6c;
      if (status == 4)
      {
        return frame.slot_44;
      }
    }
    frame.slot_48 = frame.slot_48 + 1;
    GT_STORE_P(frame.slot_4c , (LocalView_p2r9g_b13_00_NestedView_0035f00c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_0035f00c_1, frame.slot_4c)) + (-8)));
  }
  while (1);

}
