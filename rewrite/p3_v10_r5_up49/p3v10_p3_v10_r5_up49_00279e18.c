/* GT PSP EBOOT 0x00279e18 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_00279e18(Arg0Object_315c50 *value, void *value2)
{
  LocalView_p3_v10_r5_up49_00279e18_tmp *object_ptr;
  void *aux_ptr;
  s32 state;
  FUN_003304e0(gen_arru8_004fb450);
  if ((value->s32_34 != 0) && ((object_ptr = FUN_00423d74(((void *) value) + 0x20, value2), (((void *) value) + 0x24) != object_ptr)))
  {
    state = object_ptr->s32_14;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004ad358);
    }
    aux_ptr = FUN_00259444(state);
    FUN_002a9700(gen_arru8_004f305c, value, aux_ptr);
    state = object_ptr->s32_14;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004ad358);
    }
    FUN_00259460(state, value);
    object_ptr = FUN_0035b444(object_ptr, ((void *) value) + 0x24);
    FUN_4202_002579ec(&object_ptr->s32_14);
    FUN_00265d68(((void *) object_ptr) + 0x10);
    thunk_FUN_00331254(object_ptr, 0x18, 4);
    value->s32_34 = value->s32_34 + (-1);
  }
  FUN_0033057c(gen_arru8_004fb450);
  return;
}
