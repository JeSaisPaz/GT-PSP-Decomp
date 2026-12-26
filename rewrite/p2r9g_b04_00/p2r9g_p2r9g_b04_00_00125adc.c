/* GT PSP EBOOT 0x00125adc - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00125adc(s32 value, s32 value2)
{
  Frame_00125adc frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_00126794(gen_arru32_004ee8f0, gen_arru8_004868a8);
      FUN_00126794(gen_arru32_004ee8e4, gen_arru8_004868a8);
      FUN_00125c8c(gen_arru32_004ee8dc, gen_arru8_004ee8e4);
      FUN_00125a08(gen_arru32_004ee8d8);
      FUN_00125ef8(gen_arru32_004ee8d0, gen_str_0049daac, gen_arru8_004ee8d8);
      GT_STORE_P(gen_ptr_004ee8c8 , GT_LOAD_P(void, gen_ptr_00572a14));
      GT_STORE_P(gen_ptr_00572a14 , (void *) gen_arru8_004ee8c8);
      GT_STORE_P(gen_ptr_004ee8cc , (void *) gen_arru8_004ee8d0);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00125f0c(gen_arru8_004ee8d0);
    FUN_00125a48(gen_arru32_004ee8d8);
    GT_LOAD_FN(Vcall_00125adc_1, GT_LOAD_P(Vtable_00125adc_gen_ptr_004ee8dc, gen_ptr_004ee8dc)->ptr_0)(gen_arru8_004ee8dc);
    FUN_003d9878(gen_data_004ee8e4, gen_data_004ee8e8, frame.slot_2f);
    if (gen_data_004ee8e4 != 0)
    {
      FUN_00331254(gen_data_004ee8e4);
    }
    FUN_003d9878(gen_data_004ee8f0, gen_data_004ee8f4, &frame.slot_30);
    if (gen_data_004ee8f0 != 0)
    {
      FUN_00331254(gen_data_004ee8f0);
    }
  }
  return;
}
