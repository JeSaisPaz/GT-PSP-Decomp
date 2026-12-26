/* GT PSP EBOOT 0x0019c774 - leaf helper */
#include "g2m_b06.h"
void gen_g2m_b06_0019c774(void *value, Arg1Object_629ab1 *value2, u32 value3)
{
  s32 offset;
  void *aux_ptr;
  offset = ((s32) value2->u32_8) >> 1;
  if ((value2->u32_8 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value2->voidptr_4);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (value + offset))), GT_LOAD_P(void, value2->voidptr_4)));
  }
  ((FnPtr_0019c774_ptr_0) aux_ptr)(value + offset, value3, value3);
  return;
}
