/* GT PSP EBOOT 0x0024840c - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_0024840c(u32 *object, s32 value2, Arg2Object_3b0bd1 *object3)
{
  Frame_0024840c frame;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b09_00_0024840c_ptr *object_ptr;
  void *call_ptr;
  if (0 < value2)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024840c_ptr, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aad38);
      temp_ptr = 0;
    }
    else
    {
      (void) temp_ptr;
    }
    GT_LOAD_FN(Vcall_0024840c_1, GT_LOAD_P(Vtable_0024840c_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_28, object_ptr);
    temp_ptr = (void *) GT_LOAD_P(u8, frame.slot_28[0]);
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc))));
    aux_ptr = (void *) FUN_003275e0(call_ptr);
    temp_ptr = (void *) FUN_00418a2c(frame.slot_2f, aux_ptr, temp_ptr, call_ptr);
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) temp_ptr)))
    {
      call_ptr = (void *) FUN_003275e0(temp_ptr);
      FUN_00375a88(call_ptr, aux_ptr, temp_ptr);
      FUN_00240d9c(&frame.slot_2c, call_ptr, temp_ptr, 1);
      if (object != (&frame.slot_2c))
      {
        FUN_00257ad8(object, frame.slot_2c);
      }
      FUN_002579ec(&frame.slot_2c);
    }
    FUN_00331254(aux_ptr);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_28[0]), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), &frame.slot_30);
    }
  }
  return;
}
