/* GT PSP EBOOT 0x0005cc2c - leaf helper */
#include "g2m_b01.h"
void gen_g2m_b01_0005cc2c(u32 value, s32 value2, u32 value3_word, Arg3Object_f321b6 *object4)
{
  u8 value3 = (u8) value3_word;
  (void) value;
  if (value3 == '\0')
  {
    *((u32 *) ((((*((s16 *) ((((u8 *) GT_LOAD_P(LocalView_g2m_b01_NestedView_0005cc2c_1, object4->ptr_0)) + ((value2 * 0x50))) + 66808))) * 0x188) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b01_NestedView_0005cc2c_2, GT_LOAD_P(LocalView_g2m_b01_NestedView_0005cc2c_1, object4->ptr_0)->ptr_3f50)->voidptr_0)) + 0x2c)) = 0xffffffff;
  }
  return;
}
