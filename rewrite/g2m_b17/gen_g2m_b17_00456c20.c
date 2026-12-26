/* GT PSP EBOOT 0x00456c20 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_00456c20(Arg0Object_a34558 *object)
{
  u32 state;
  state = FUN_003582b0(gen_arrs32_00573490);
  if ((GT_LOAD_P(LocalView_g2m_b17_NestedView_00456c20_1, object->ptr_0)->u32_8 <= state) || ((*((s32 *) ((state * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b17_NestedView_00456c20_1, object->ptr_0)->voidptr_4)))) == 0))
  {
    FUN_003569fc();
  }
  return;
}
