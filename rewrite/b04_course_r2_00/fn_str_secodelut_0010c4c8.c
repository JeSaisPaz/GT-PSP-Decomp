/* GT PSP EBOOT 0x0010c4c8 - leaf helper */
#include "b04_course_r2_00.h"
void *fn_str_secodelut_0010c4c8(void *value, s32 value2, void *value3)
{
  u8 *value_bytes = (u8 *) value;
  Frame_0010c4c8 frame;
  s32 state;
  void *aux_ptr;
  Vtable_0010c4c8_tmp *object_ptr;
  FUN_0029ba9c(&frame.slot_44, gen_str_0049d7f8);
  if (frame.slot_44 != 0)
  {
    FUN_0027d0f4(&frame.slot_40, &frame.slot_44);
    if (GT_LOAD_P(LocalView_b04_course_r2_00_0010c4c8_obj1, frame.slot_40) != 0)
    {
      FUN_00381eb8(&frame.slot_48, value3, frame.slot_4f);
      FUN_002692d4(frame.slot_3c, &frame.slot_48);
      if ((GT_LOAD_P(u8, frame.slot_48) + (-0xc)) != gen_arru8_00570fd0)
      {
        state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff);
        if (state < 1)
        {
          FUN_0038142c(GT_LOAD_P(u8, frame.slot_48) + (-0xc), &frame.slot_50);
        }
      }
      if (GT_LOAD_P(LocalView_b04_course_r2_00_0010c4c8_obj1, frame.slot_40) == 0)
      {
        FUN_00257b7c(gen_arru8_0049d804);
      }
      object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_b04_course_r2_00_0010c4c8_obj1, frame.slot_40)))[0]);
      GT_LOAD_FN(Vcall_0010c4c8_1, object_ptr->ptr_9c)(&frame.slot_4c, GT_LOAD_P(LocalView_b04_course_r2_00_0010c4c8_obj1, frame.slot_40), frame.slot_3c);
      FUN_00257ad8(&frame.slot_44, frame.slot_4c);
      FUN_002579ec(&frame.slot_4c);
      if (frame.slot_44 != 0)
      {
        FUN_00268410(frame.slot_38, &frame.slot_44);
        if (frame.slot_38[0] == 0)
        {
          FUN_00257b7c(gen_str_0049d80c);
        }
        aux_ptr = FUN_00267ffc(frame.slot_38[0]);
        FUN_00378830(value, aux_ptr, value2);
        *((value_bytes + value2) + (-1)) = 0;
        FUN_4202_002579ec(frame.slot_38);
        FUN_002579ec(frame.slot_3c);
        FUN_002579ec(&frame.slot_40);
        aux_ptr = (void *) 1;
        goto label_1;
      }
      FUN_002579ec(frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_40);
  }
  FUN_00378830(value, value3, value2);
  *((value_bytes + value2) + (-1)) = 0;
  aux_ptr = 0;
  label_1:
  FUN_4218_002579ec(&frame.slot_44);

  return aux_ptr;
}
