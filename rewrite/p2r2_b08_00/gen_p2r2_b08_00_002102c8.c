/* GT PSP EBOOT 0x002102c8 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002102c8(Arg0Object_5dffd3 *value, Arg1Object_fc882f *object2)
{
  volatile u8 gt_stack_pad[16];
  (void) gt_stack_pad[0];
  s32 state;
  s32 status;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0xac;
  FUN_00330888(aux_ptr);
  state = value->s32_108;
  while (1)
  {
    status = 0;
    if (state != 0)
    {
      FUN_00330b2c(aux_ptr);
      status = value->s32_108;
    }
    if (status == value->s32_108)
      break;
    state = value->s32_108;
  }

  value->s32_108 = 1;
  FUN_9dd0_00378830(((void *) value) + 0x18d, GT_LOAD_P(s8, object2->ptr_0), 0x1f);
  FUN_b73d_00330b24(aux_ptr);
  FUN_00324c74(((void *) value) + 0xd8);
  FUN_00324c44(aux_ptr);
  return;
}
