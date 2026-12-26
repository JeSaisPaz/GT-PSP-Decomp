/* GT PSP EBOOT 0x000e8dcc - leaf helper */
#include "g2m_b03.h"
void *gen_g2m_b03_000e8dcc(Arg0Object_be0548 *value, Arg1Object_159a00 *value2)
{
  value2->u8_88 = 0;
  value2->s32_80 = value2->s32_80 + 1;
  return GT_LOAD_FN(Vcall_000e8dcc_1, GT_LOAD_P(Vtable_000e8dcc_obj1, ((LocalView_g2m_b03_000e8dcc_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_f4)(GT_LOAD_P(void, value->voidptr_538), 0, 0xffffffff, 2, value2, 0x90);
}
