/* GT PSP EBOOT 0x00268fc0 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00268fc0(u8 *object, u32 value2, s32 value3, void *value4)
{
  Frame_00268fc0 frame;
  LocalView_p3_alclean_04_00268fc0_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  s32 offset;
  void *data_ptr;
  (void) value2;
  if (0 < value3)
  {
    FUN_00268410(&frame.slot_3c, gt_ptr_from_u32(value2));
    FUN_00294a70(frame.slot_38);
    offset = 0;
    call_ptr = value4;
    do
    {
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00268fc0_tmp, frame.slot_38[0]);
      data_ptr = ((LocalView_p3_alclean_04_00268fc0_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_00268fc0_tmp, frame.slot_38[0]) + 0x14));
      if (GT_LOAD_P(LocalView_p3_alclean_04_00268fc0_tmp, frame.slot_38[0]) == 0)
      {
        FUN_00257b7c(gen_str_004ac774);
      }
      aux_ptr = GT_LOAD_P(u8, object_ptr->ptr_18);
      if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
      {
        fn_str_vector_m_insert_aux_f360_0038603c(data_ptr, aux_ptr, call_ptr);
      }
      else
      {
        data_ptr = 0;
        temp_ptr = aux_ptr;
        if (aux_ptr != 0)
        {
          thunk_FUN_e187_00272abc(aux_ptr, call_ptr);
          temp_ptr = GT_LOAD_P(u8, object_ptr->ptr_18);
        }
        GT_STORE_P(object_ptr->ptr_18 , (void *) (((u8 *) temp_ptr) + 4));
      }
      offset = offset + 1;
      call_ptr = ((u8 *) call_ptr) + 4;
    }
    while (value3 != offset);
    if (frame.slot_3c == 0)
    {
      FUN_70d5_00257b7c(gen_str_004ac754, 0);
    }
    FUN_002af7f0(&frame.slot_40, frame.slot_3c, value3, value4);
    if (((void *) object) != (&frame.slot_40))
    {
      FUN_70d5_00257ad8(object, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    FUN_002579ec(frame.slot_38);
    FUN_4202_002579ec(&frame.slot_3c);
  }
  return;
}
