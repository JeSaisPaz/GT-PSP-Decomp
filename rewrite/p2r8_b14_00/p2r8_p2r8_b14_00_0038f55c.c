/* GT PSP EBOOT 0x0038f55c - leaf helper */
#include "p2r8_b14_00.h"
void p2r8_p2r8_b14_00_0038f55c(u32 value, Arg1Object_507039 *value2)
{
  Frame_0038f55c frame;
  s32 state;
  LocalView_p2r8_b14_00_0038f55c_ptr *object_ptr;
  u8 *cursor;
  void *aux_ptr;
  do
  {
    if (value2 == 0)
    {
      return;
    }
    p2r8_p2r8_b14_00_0038f55c(value, GT_LOAD_P(void, value2->voidptr_c));
    object_ptr = GT_LOAD_P(LocalView_p2r8_b14_00_0038f55c_ptr, value2->ptr_18);
    aux_ptr = GT_LOAD_P(void, value2->voidptr_8);
    if (object_ptr == 0)
    {
      label_1:
      cursor = GT_LOAD_P(void, value2->voidptr_10);

    }
    else
    {
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0038f55c_1, GT_LOAD_P(Vtable_0038f55c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_1;
      }
      cursor = GT_LOAD_P(void, value2->voidptr_10);
    }
    if (((cursor + (-0xc)) != gen_arru8_00571298) && ((state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), state < 1)))
    {
      thunk_FUN_182d_00331254(cursor + (-0xc), frame.slot_30);
    }
    FUN_1eba_00331254(value2);
    value2 = aux_ptr;
  }
  while (1);
}
