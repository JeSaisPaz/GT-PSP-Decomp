/* GT PSP EBOOT 0x00415348 - leaf helper */
#include "p2r9g_b16_00.h"
s32 *p2r9g_p2r9g_b16_00_00415348(void *value, s32 value2_word)
{
  s8 value2 = (s8) value2_word;
  u8 word;
  LocalView_p2r9g_b16_00_00415348_ptr *object_ptr;
  s32 *aux_ptr;
  aux_ptr = (void *) gen_arrs32_00570fdc;
  if (value != 0)
  {
    object_ptr = (void *) fn_str_basic_string_s_create_0038143c(value, 0);
    aux_ptr = (void *) (&object_ptr->s8_c);
    if (value == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      object_ptr->s8_c = value2;
    }
    else
    {
      FUN_00332018(aux_ptr, (s32) value2, value);
    }
    word = gen_u8_004b3430;
    GT_STORE_P(object_ptr->ptr_0 , (void *) value);
    object_ptr->s32_8 = 0;
    *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value) + (u32) (__UINTPTR_TYPE__) aux_ptr))) = word;
  }
  return aux_ptr;
}
