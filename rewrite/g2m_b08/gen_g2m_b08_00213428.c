/* GT PSP EBOOT 0x00213428 - leaf helper */
#include "g2m_b08.h"
void gen_g2m_b08_00213428(u32 value, Arg1Object_07fa45 *value2)
{
  s32 state;
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  FUN_003304e0(gen_arru8_004f2250);
  state = value2->s32_c8;
  if ((value2->u8_e9 == '\0') && (value2->s32_a8 == 0))
  {
    GT_LOAD_FN(Vcall_00213428_1, GT_LOAD_P(Vtable_00213428_gen_ptr_004f2248, ((LocalView_g2m_b08_00213428_gen_ptr_004f2248 *) GT_LOAD_P(void, gen_ptr_004f2248))->ptr_0)->ptr_1c)(GT_LOAD_P(void, gen_ptr_004f2248), state, value2->u32_b8, 1);
  }
  else
    if (state != 0)
  {
    FUN_00331254(state);
  }
  FUN_0033057c(gen_arru8_004f2250);
  return;
}
