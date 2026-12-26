/* GT PSP EBOOT 0x003f4a7c - leaf helper */
#include "p2_b15_01.h"
u32 gen_p2_b15_01_003f4a7c(Arg0Object_48b8ca *value, Arg1Object_237356 *object2, u32 value3, float fvalue4)
{
  void *aux_ptr;
  s32 state;
  u8 word;
  s32 *temp_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_003f4a7c_1, GT_LOAD_P(Vtable_003f4a7c_object2, object2->ptr_0)->ptr_114)(object2, object2, gt_ptr_from_u32(value3), fvalue4);
  if ((aux_ptr == 0) || ((temp_ptr = FUN_001b9608(aux_ptr), aux_ptr == temp_ptr)))
  {
    word = 0;
  }
  else
  {
    state = FUN_dcc1_001b94dc(aux_ptr);
    word = 1;
    if (state != 0)
    {
      aux_ptr = FUN_001b94dc(aux_ptr);
      word = aux_ptr == GT_LOAD_P(void, value->voidptr_1c);
    }
  }
  return (u8) (word);
}
