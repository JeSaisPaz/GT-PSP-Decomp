/* GT PSP EBOOT 0x0027d8a0 - leaf helper */
#include "p2_b09_00.h"
void *gen_p2_b09_00_0027d8a0(void *value, Arg1Object_a651a5 *value2, Arg2Object_412dbd *object3)
{
  Frame_0027d8a0 frame;
  u32 result;
  s32 *aux_ptr;
  void *temp_ptr;
  temp_ptr = GT_LOAD_P(void, object3->ptr_0);   /* lw s1,(a2) at entry */
  if (temp_ptr != 0)
  {
    if (value2->s32_28 == 0)
    {
      if (((void *) object3) != ((void *) (&value2->voidptr_30)))
      {
        FUN_b3b3_00257ad8((void *) (&value2->voidptr_30), temp_ptr);
      }
      label_1:
      thunk_FUN_6a20_00272abc(value, object3);

      return value;
    }
    if (GT_LOAD_P(void, value2->voidptr_30) != 0)
    {
      result = GT_LOAD_FN(Vcall_0027d8a0_1, GT_LOAD_P(Vtable_0027d8a0_obj1, ((LocalView_p2_b09_00_0027d8a0_obj1 *) GT_LOAD_P(void, value2->voidptr_30))->ptr_0)->ptr_24)(GT_LOAD_P(void, value2->voidptr_30), value2, object3);
      temp_ptr = FUN_00272f20(temp_ptr, result);
      if (temp_ptr != 0)
        goto label_1;
      aux_ptr = GT_LOAD_P(void, value2->voidptr_30);
      if (aux_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        temp_ptr = 0;
      }
      else
      {
        (void) temp_ptr;
      }
      /* slot 0x68 of the aux object's own vtable (lw v0,(s0) with s0 = value2->voidptr_30) */
      GT_LOAD_FN(Vcall_0027d8a0_2, GT_LOAD_P(Vtable_0027d8a0_object3, ((Arg2Object_412dbd *) aux_ptr)->ptr_0)->ptr_68)(frame.slot_30, aux_ptr, object3);
      if (frame.slot_30[0] != 0)
      {
        thunk_FUN_e187_00272abc(value, frame.slot_30);
        FUN_4202_002579ec(frame.slot_30);
        return value;
      }
      FUN_4202_002579ec(frame.slot_30);
    }
  }
  FUN_00272aa0(value);
  return value;
}
