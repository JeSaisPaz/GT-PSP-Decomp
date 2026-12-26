/* GT PSP EBOOT 0x00421bfc - leaf helper */
#include "p2r8_b16_00.h"
void p2r8_p2r8_b16_00_00421bfc(u32 value, Arg1Object_2b8b0c *value2)
{
  void *aux_ptr;
  while (value2 != 0)
  {
    p2r8_p2r8_b16_00_00421bfc(value, GT_LOAD_P(void, value2->voidptr_c));
    aux_ptr = GT_LOAD_P(void, value2->voidptr_8);
    FUN_002579ec(((void *) value2) + 0x14);
    FUN_00265d68(((void *) value2) + 0x10);
    thunk_FUN_2d65_00257c54(value2, 0x18, 4);
    value2 = aux_ptr;
  }

  return;
}
