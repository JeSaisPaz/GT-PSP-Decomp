/* GT PSP EBOOT 0x0032eda0 - leaf helper */
#include "p2r9g_b12_00.h"
void fn_str_superport_psp_0032eda0(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0032ea98(gen_arru32_00565198, gen_arru8_005651b4);
      FUN_0031d8d4(gen_arru32_005651ac, GT_LOAD_P(void, gen_ptr_004dcc8c), gen_arru8_00565198);
      GT_STORE_P(gen_ptr_005651a4 , GT_LOAD_P(void, gen_ptr_005733f0));
      GT_STORE_P(gen_ptr_005733f0 , (void *) gen_arru8_005651a4);
      GT_STORE_P(gen_ptr_005651a8 , (void *) gen_arru8_005651ac);
      FUN_0031cbe0(gen_arru32_0056518c, gen_code_0032ea3c, gen_code_0032ea54, gen_code_0032ea6c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_0031cbf8(gen_arru8_0056518c);
    FUN_0031d8e8(gen_arru8_005651ac);
    GT_LOAD_FN(Vcall_0032eda0_1, GT_LOAD_P(Vtable_0032eda0_gen_ptr_00565198, ((LocalView_p2r9g_b12_00_0032eda0_gen_ptr_00565198 *) GT_LOAD_P(void, gen_ptr_00565198))->ptr_0)->ptr_0)(gen_arru8_00565198);
    return;
  }
  return;
}
