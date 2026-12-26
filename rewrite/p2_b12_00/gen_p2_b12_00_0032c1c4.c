/* GT PSP EBOOT 0x0032c1c4 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0032c1c4(Arg0Object_c48f1a *value)
{
  u32 result;
  void *aux_ptr;
  FUN_0032c110(value);
  if (value->u8_4 != '\0')
  {
    result = FUN_0032a0b0();
    aux_ptr = FUN_00331214();
    FUN_003304e0(aux_ptr);
    sceNetAdhocMatchingTerm_00476e88();
    gen_data_00565164 = fn_str_pdi_radm_0032b17c(0x1800, 1);
    FUN_0033057c(aux_ptr);
    FUN_0032a0a4(result);
  }
  FUN_003304e0(((void *) value) + 0x8fc);
  FUN_0032b548(value);
  value->u32_12a8 = 0xffffffff;
  value->u8_4 = 0;
  value->u32_14 = 0;
  return FUN_0033057c(((void *) value) + 0x8fc);
}
