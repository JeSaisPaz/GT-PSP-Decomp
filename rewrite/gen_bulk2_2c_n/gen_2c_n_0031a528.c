/* GT PSP EBOOT 0x0031a528 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031a528(u32 value)
{
  GenFrame_0031a528 frame;
  GenObj_2c_n_0031a528_ptr *entry;
  s32 state;
  u32 word;
  gen_callee_003304e0(gen_arru8_00564b00);
  gen_callee_00470a68(frame.f_1c, value, frame.f_1f);
  entry = gen_callee_0044a950(gen_arru8_00564ae8, frame.f_1c);
  word = 0;
  if (((void *) entry) != gen_arru32_00564aec)
  {
    word = entry->f_14;
  }
  if ((((void *) (((GenObj_2c_n_0031a528_ptr *) ((void *) GT_LOAD_P(GenObj_2c_n_0031a528_ptr, frame.f_1c[0]) + (-0xc))))) != gen_arru8_00573498) && ((state = gen_callee_0035c804(((GenObj_2c_n_0031a528_ptr *) ((void *) GT_LOAD_P(GenObj_2c_n_0031a528_ptr, frame.f_1c[0]) + (-4))), 0xffffffff), state < 1)))
  {
    gen_callee_00470884(((GenObj_2c_n_0031a528_ptr *) ((void *) GT_LOAD_P(GenObj_2c_n_0031a528_ptr, frame.f_1c[0]) + (-0xc))), &frame.f_20);
  }
  gen_callee_0033057c(gen_arru8_00564b00);
  return word;
}
