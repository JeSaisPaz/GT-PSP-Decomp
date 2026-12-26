/* GT PSP EBOOT 0x003b9210 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003b9210(Arg0Object_8714ed *value)
{
  s32 offset;
  void *aux_ptr;
  offset = ((s32) value->u32_10) >> 1;
  if ((value->u32_10 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_c);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + offset))), GT_LOAD_P(void, value->voidptr_c)));
  }
  ((FnPtr_003b9210_ptr_0) aux_ptr)(value->s32_4 + offset);
  return;
}
