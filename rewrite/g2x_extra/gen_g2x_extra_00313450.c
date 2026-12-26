/* GT PSP EBOOT 0x00313450 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00313450(Arg0Object_c2239e *value)
{
  s32 state;
  while (1)
  {
    FUN_00324c44(((void *) value) + 0x192c);
    if (value->u8_19dc == '\0')
      break;
    state = FUN_003086b8(GT_LOAD_P(LocalView_g2x_extra_NestedView_00313450_1, value->ptr_19e0), ((void *) value) + 0x19e4);
    if (state < 0)
    {
      value->s32_19f8 = state;
      if (value->s32_19fc != 0)
      {
        GT_LOAD_P(LocalView_g2x_extra_NestedView_00313450_2, GT_LOAD_P(LocalView_g2x_extra_NestedView_00313450_1, value->ptr_19e0)->ptr_8)->s32_ec = value->s32_19fc;
      }
    }
    FUN_00324c74(((void *) value) + 0x1958);
  }

  return;
}
