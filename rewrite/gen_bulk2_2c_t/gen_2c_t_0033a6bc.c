/* GT PSP EBOOT 0x0033a6bc - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_0033a6bc(GenObj_2c_t_arg0_3e3d1f *value)
{
  s32 state;
  state = gen_callee_00332170(GT_LOAD_P(void, value->f_4), GT_LOAD_P(void, value->f_58), value->f_c);
  return (u8) (state != 0);
}
