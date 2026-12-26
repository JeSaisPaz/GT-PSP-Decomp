/* GT PSP EBOOT 0x002135b4 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002135b4(void)
{
  Frame_002135b4 frame;
  LocalView_p2r2_b08_00_002135b4_ptr *object_ptr;
  s32 state;
  u32 *aux_ptr;
  FUN_003304e0(gen_arru8_004f2250);
  object_ptr = (LocalView_p2r2_b08_00_002135b4_ptr *) GT_LOAD_P(void, gen_ptr_004f2240);
  if (GT_LOAD_P(void, gen_ptr_004f2240) != 0)
  {
    GT_STORE_P(gen_ptr_004f2240 , 0);
    GT_STORE_P(frame.slot_2c[0] , gen_arru8_00570fdc);
    FUN_1eba_003eaf60(frame.slot_2c, &gen_word_004f2244);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(aux_ptr, frame.slot_30);
    }
    if (GT_LOAD_P(void, gen_ptr_004f2248) != 0)
    {
      FUN_4202_00257930(GT_LOAD_P(void, gen_ptr_004f2248));
    }
    GT_STORE_P(gen_ptr_004f2248 , 0);
    thunk_FUN_0030c29c(object_ptr);
    GT_LOAD_FN(Vcall_002135b4_1, GT_LOAD_P(Vtable_002135b4_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  }
  FUN_0033057c(gen_arru8_004f2250);
  return;
}
