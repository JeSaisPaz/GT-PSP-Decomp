/* GT PSP EBOOT 0x0031a484 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031a484(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324dcc(gen_arru8_00564b00);
      GT_STORE_P(gen_ptr_00564af8 , gen_arru8_00564aec);
      gen_data_00564afc = 0;
      gen_data_00564aec = 0;
      gen_data_00564af0 = 0;
      GT_STORE_P(gen_ptr_00564af4 , gen_arru8_00564aec);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_0044a874(gen_arru8_00564ae8, gen_data_00564af0);
    gen_callee_00324dc4(gen_arru8_00564b00);
    return;
  }
  return;
}
