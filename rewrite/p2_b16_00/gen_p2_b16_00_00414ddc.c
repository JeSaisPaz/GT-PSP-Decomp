/* GT PSP EBOOT 0x00414ddc - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_00414ddc(u32 value, Arg1Object_834f0b *object2)
{
  Frame_00414ddc frame;
  s32 state;
  u32 *aux_ptr;
  u32 word;
  (void) value;
  word = object2->u32_0;
  FUN_00358094(object2);
  if (object2->u32_c != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object2->voidptr_c));
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object2->voidptr_8)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object2->voidptr_8)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_20);
  }
  thunk_FUN_2d65_00257c54(object2, 0x10, 4);
  return word;
}
