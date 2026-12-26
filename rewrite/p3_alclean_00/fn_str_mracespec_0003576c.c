/* GT PSP EBOOT 0x0003576c - leaf helper */
#include "p3_alclean_00.h"
u32 fn_str_mracespec_0003576c(s32 *object, void *object2)
{
  Frame_0003576c frame;
  u32 result;
  LocalView_p3_alclean_00_0003576c_tmp2 *object_ptr;
  void *aux_ptr;
  s32 offset;
  LocalView_p3_alclean_00_0003576c_ptr *item_ptr;
  s32 state;
  FUN_00034fbc(&frame.slot_21c, object2);
  if (frame.slot_21c == 0)
  {
    FUN_00257b7c(gen_str_00497bf8);
  }
  result = FUN_00034dc4(frame.slot_21c);
  item_ptr = (void *) (&frame.slot_210);
  FUN_4202_002579ec(&frame.slot_21c);
  FUN_00294a70(frame.slot_218);
  state = FUN_0012cf8c(result, item_ptr);
  if (state != 0)
  {
    while (1)
    {
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0003576c_tmp2, frame.slot_218[0]);
      if ((frame.slot_210 != (-1)) || (item_ptr->s32_4 != (-1)))
      {
        if (GT_LOAD_P(LocalView_p3_alclean_00_0003576c_tmp2, frame.slot_218[0]) == 0)
        {
          FUN_00257b7c(gen_str_00497c1c);
        }
        FUN_1eba_00259ee8(frame.slot_220, 0, ((u32 *) item_ptr)[0], ((u32 *) item_ptr)[1]);
        aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_18);
        if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
        {
          fn_str_vector_m_insert_aux_0038603c(((void *) object_ptr) + 0x14, aux_ptr, frame.slot_220);
        }
        else
        {
          offset = 0;
          if (aux_ptr != 0)
          {
            thunk_FUN_b3b3_00272abc(aux_ptr, frame.slot_220);
            offset = object_ptr->s32_18;
          }
          object_ptr->s32_18 = offset + 4;
        }
        FUN_002579ec(frame.slot_220);
      }
      item_ptr = ((void *) item_ptr) + 8;
      if (((void *) item_ptr) == ((s32 *) (((u8 *) frame.slot_20c) + 476)))
        break;
      frame.slot_210 = item_ptr->s32_0;
    }

  }
  if (((void *) object) != frame.slot_218)
  {
    FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p3_alclean_00_0003576c_tmp2, frame.slot_218[0]));
  }
  return FUN_002579ec(frame.slot_218);
}
