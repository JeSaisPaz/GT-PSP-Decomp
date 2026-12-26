/* GT PSP EBOOT 0x0020b080 - leaf helper */
#include "p2r7_b08_00.h"
void p2r7_p2r7_b08_00_0020b080(void *value, Arg1Object_629ab1 *value2, u32 value3)
{
  s32 offset;
  void *aux_ptr;
  offset = ((s32) value2->u32_8) >> 1;
  if ((value2->u32_8 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value2->voidptr_4);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (value + offset))), GT_LOAD_P(void, value2->voidptr_4));
  }
  ((FnPtr_0020b080_ptr_0) aux_ptr)(value + offset, value3, value3);
  return;
}
