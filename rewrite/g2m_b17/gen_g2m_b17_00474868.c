/* GT PSP EBOOT 0x00474868 - leaf helper */
#include "g2m_b17.h"
s32 gen_g2m_b17_00474868(Arg0Object_6c2009 *value)
{
  s32 offset;
  s32 state;
  s32 status;
  if ((value->u32_2c & 8) != 0)
  {
    offset = FUN_0035d534(((void *) value) + 0x24);
    if (offset != 0)
    {
      offset = value->s32_c - value->s32_8;
      if (GT_LOAD_P(void, value->voidptr_90) == 0)
      {
        FUN_003569fc();
      }
      state = GT_LOAD_FN(Vcall_00474868_1, GT_LOAD_P(Vtable_00474868_obj1, ((LocalView_g2m_b17_00474868_obj1 *) GT_LOAD_P(void, value->voidptr_90))->ptr_0)->ptr_14)(((LocalView_g2m_b17_00474868_obj1 *) GT_LOAD_P(void, value->voidptr_90)));
      if (state < 0)
      {
        return offset;
      }
      state = FUN_0035da08(((void *) value) + 0x24);
      status = GT_LOAD_FN(Vcall_00474868_1, GT_LOAD_P(Vtable_00474868_obj1, ((LocalView_g2m_b17_00474868_obj1 *) GT_LOAD_P(void, value->voidptr_90))->ptr_0)->ptr_20)(((LocalView_g2m_b17_00474868_obj1 *) GT_LOAD_P(void, value->voidptr_90)));
      if (status == 0)
      {
        GenTrap();
      }
      return offset + (state / status);
    }
  }
  return -1;
}
