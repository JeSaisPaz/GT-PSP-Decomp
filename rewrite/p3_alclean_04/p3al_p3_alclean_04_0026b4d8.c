/* GT PSP EBOOT 0x0026b4d8 - leaf helper */
#include "p3_alclean_04.h"
Arg0Object_d1a272 *p3al_p3_alclean_04_0026b4d8(Arg0Object_d1a272 *object, u32 value2, Arg2Object_9eba0d *object3)
{
  Frame_0026b4d8 frame;
  LocalView_p3_alclean_04_0026b4d8_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *cursor;
  u32 *call_ptr;
  void *data_ptr;
  s32 offset;
  s32 state;
  FUN_00294a70(object);
  data_ptr = GT_LOAD_P(void, object3->voidptr_0);
  object_ptr = FUN_00267ffc(value2);
  aux_ptr = FUN_00378a4c(object_ptr, data_ptr);
  offset = *((s32 *) (((u8 *) data_ptr) + (-0xc)));
  if (aux_ptr != 0)
  {
    do
    {
      FUN_0042086c(frame.slot_40, object_ptr, aux_ptr, &frame.slot_4d);
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_04_0026b4d8_tmp, object->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ac774);
      }
      FUN_002692d4(frame.slot_48, frame.slot_40);
      temp_ptr = GT_LOAD_P(u8, object_ptr->ptr_18);
      if (temp_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
      {
        fn_str_vector_m_insert_aux_b23f_0038603c(((void *) object_ptr) + 0x14, GT_LOAD_P(u8, object_ptr->ptr_18), frame.slot_48);
      }
      else
      {
        cursor = 0;
        if (temp_ptr != 0)
        {
          thunk_FUN_b3b3_00272abc(temp_ptr, frame.slot_48);
          cursor = GT_LOAD_P(u8, object_ptr->ptr_18);
        }
        GT_STORE_P(object_ptr->ptr_18 , cursor + 4);
      }
      object_ptr = (LocalView_p3_alclean_04_0026b4d8_tmp *) (((u8 *) aux_ptr) + offset);
      FUN_002579ec(frame.slot_48);
      aux_ptr = FUN_00378a4c(object_ptr, data_ptr);
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_40[0]), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_4f);
      }
    }
    while (aux_ptr != 0);
  }
  FUN_00381eb8(&frame.slot_44, object_ptr, &frame.slot_4e);
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_04_0026b4d8_tmp, object->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac774);
  }
  FUN_002692d4(frame.slot_4c, &frame.slot_44);
  aux_ptr = GT_LOAD_P(u8, object_ptr->ptr_18);
  if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
  {
    fn_str_vector_m_insert_aux_b23f_0038603c(((void *) object_ptr) + 0x14, GT_LOAD_P(u8, object_ptr->ptr_18), frame.slot_4c);
  }
  else
  {
    data_ptr = 0;
    if (aux_ptr != 0)
    {
      thunk_FUN_b3b3_00272abc(aux_ptr, frame.slot_4c);
      data_ptr = GT_LOAD_P(u8, object_ptr->ptr_18);
    }
    GT_STORE_P(object_ptr->ptr_18 , (void *) (((u8 *) data_ptr) + 4));
  }
  FUN_002579ec(frame.slot_4c);
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p3_alclean_04_0026b4d8_tmp, frame.slot_44), gen_arru8_00570fd0))
  {
    FUN_0038142c(((LocalView_p3_alclean_04_0026b4d8_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_0026b4d8_tmp, frame.slot_44) + (-0xc))), &frame.slot_50);
  }
  return object;
}
