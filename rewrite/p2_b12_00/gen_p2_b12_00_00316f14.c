/* GT PSP EBOOT 0x00316f14 - leaf helper */
#include "p2_b12_00.h"
s16 *gen_p2_b12_00_00316f14(s16 *object, s8 *object2)
{
  Frame_00316f14 frame;
  s16 state;
  s16 *aux_ptr;
  aux_ptr = object;
  GT_STORE_P(frame.slot_20[0] , (void *) object2);
  do
  {
    if ((*(u8 *) (void *) &GT_LOAD_P(LocalView_p2_b12_00_NestedView_00316f14_1, frame.slot_20[0])->u32_0) == '\0')
    {
      *aux_ptr = 0;
      return object;
    }
    state = FUN_00316e1c(frame.slot_20, 1);
    *aux_ptr = state;
    aux_ptr = (s16 *) (((u8 *) aux_ptr) + 2);
  }
  while (state != 0);
  return 0;
}
