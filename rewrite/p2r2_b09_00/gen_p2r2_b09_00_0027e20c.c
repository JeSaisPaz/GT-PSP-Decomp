/* GT PSP EBOOT 0x0027e20c - std::map<script holder, T>::operator[] with a script-side "less" functor */
#include "p2r2_b09_00.h"
#include "../include/script_less.h"
void *gen_p2r2_b09_00_0027e20c(Arg0Object_a6aa97 *value, void *value2)
{
  Frame_0027e20c frame;
  LocalView_p2r2_b09_00_0027e20c_tmp *object_ptr;
  GT_STORE_P(frame.slot_40 , (void *) (&value->ptr_14));
  FUN_0027d8a0(&frame.slot_5c, value, value2);
  object_ptr = FUN_004247ac(GT_LOAD_P(LocalView_p2r2_b09_00_0027e20c_tmp, frame.slot_40), &frame.slot_5c);
  if ((((void *) value) + 0x18) == object_ptr
      || script_less(GT_LOAD_P(void, value->ptr_14), &frame.slot_5c, &object_ptr->u32_10) != 0)
  {
    FUN_00272aa0(frame.slot_60);
    thunk_FUN_6c6e_00272abc(frame.slot_54, &frame.slot_5c);
    thunk_FUN_6c6e_00272abc(frame.slot_50, frame.slot_60);
    object_ptr = FUN_00424d70(GT_LOAD_P(LocalView_p2r2_b09_00_0027e20c_tmp, frame.slot_40), object_ptr, frame.slot_54);
    FUN_002579ec(frame.slot_50);
    FUN_002579ec(frame.slot_54);
    FUN_002579ec(frame.slot_60);
  }
  FUN_73c9_002579ec(&frame.slot_5c);
  return ((void *) object_ptr) + 0x14;
}
