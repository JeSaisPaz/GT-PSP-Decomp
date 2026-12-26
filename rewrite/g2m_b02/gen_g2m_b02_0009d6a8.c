/* GT PSP EBOOT 0x0009d6a8 - leaf helper */
#include "g2m_b02.h"
void gen_g2m_b02_0009d6a8(Arg0Object_b06f39 *value)
{
  GT_LOAD_P(LocalView_g2m_b02_NestedView_0009d6a8_1, value->ptr_54)->u32_18 = 0;
  GT_LOAD_P(LocalView_g2m_b02_NestedView_0009d6a8_1, value->ptr_54)->u32_14 = 0;
  thunk_FUN_001556a8(GT_LOAD_P(LocalView_g2m_b02_NestedView_0009d6a8_1, value->ptr_54));
  return;
}
