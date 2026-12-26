/* GT PSP EBOOT 0x0034dee8 - leaf helper */
#include "p2r9g_b13_00.h"
u32 p2r9g_p2r9g_b13_00_0034dee8(Arg0Object_0eb24a *value)
{
  u8 word;
  u8 data_word;
  u8 *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_20);
  data_word = aux_ptr < (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value->voidptr_18)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_1c)))));
  if (data_word)
  {
    value->u32_c = 1;
    value->u8_8 = *aux_ptr;
    word = *aux_ptr;
    GT_STORE_P(value->ptr_20 , (void *) (aux_ptr + 1));
    value->s8_10 = (s8) (((~((u32) word)) & 0xff) >> 7);
  }
  return (u8) (data_word);
}
