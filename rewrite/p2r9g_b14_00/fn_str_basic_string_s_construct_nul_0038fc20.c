/* GT PSP EBOOT 0x0038fc20 - leaf helper */
#include "p2r9g_b14_00.h"
s32 *fn_str_basic_string_s_construct_nul_0038fc20(u8 *object, u8 *object2)
{
  u8 word;
  LocalView_p2r9g_b14_00_0038fc20_ptr *object_ptr;
  void *aux_ptr;
  s32 *temp_ptr;
  if (object == object2)
  {
    temp_ptr = (void *) gen_arrs32_005712a4;
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) (object2 - object));
    if ((object == 0) && (object2 != 0))
    {
      FUN_00356adc(gen_str_0049b688);
    }
    object_ptr = (void *) fn_str_basic_string_s_create_d951_0038fb20(aux_ptr, 0);
    temp_ptr = (void *) (&object_ptr->u8_c);
    if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      object_ptr->u8_c = *object;
    }
    else
    {
      FUN_00375a88(temp_ptr, object, aux_ptr);
    }
    word = gen_u8_004bb760;
    GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
    object_ptr->s32_8 = 0;
    *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) temp_ptr))) = word;
  }
  return temp_ptr;
}
