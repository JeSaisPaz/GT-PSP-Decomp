/* GT PSP EBOOT 0x000fc5b0 - leaf helper */
#include "g2m_b03.h"
void gen_g2m_b03_000fc5b0(s32 value, Arg1Object_571b6f *object2, void *value3)
{
  Frame_000fc5b0 frame;
  u32 *aux_ptr;
  s32 state;
  LocalView_g2m_b03_000fc5b0_ptr2 *object_ptr;
  s32 *temp_ptr;
  FUN_003b9250(frame.slot_44, value + 0xc);
  FUN_003156b8(frame.slot_38, frame.slot_44, value3, 0);
  FUN_00314a98(frame.slot_44);
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b03_000fc5b0_ptr2, object2->ptr_0);
  if (object_ptr == 0)
  {
    if ((gen_u8_00571290 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571290), state != 0)))
    {
      gen_data_0057187c = 0;
      gen_data_00571880 = 0;
      gen_data_00571878 = 0;
      FUN_00360494(gen_arru8_00571290);
      aux_ptr = (void *) gen_arru32_00571878;
    }
    else
    {
      aux_ptr = (void *) gen_arru32_00571878;
    }
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000fc5b0_1, GT_LOAD_P(Vtable_000fc5b0_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr));
  }
  temp_ptr = (void *) FUN_00314f18(aux_ptr);
  if (temp_ptr != 0)
  {
    FUN_00315244(frame.slot_50, temp_ptr, object2);
    FUN_00314bf0(frame.slot_38, frame.slot_50);
    FUN_00314a98(frame.slot_50);
  }
  FUN_000fc0cc(value);
  FUN_00314a98(frame.slot_38);
  return;
}
