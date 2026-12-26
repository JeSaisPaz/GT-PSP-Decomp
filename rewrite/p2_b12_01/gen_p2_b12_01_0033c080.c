/* GT PSP EBOOT 0x0033c080 - leaf helper */
#include "p2_b12_01.h"
extern u8 gen_code_0033dad0[];
extern u8 gen_code_003407b0[];
extern u8 gen_code_00341eb8[];
void gen_p2_b12_01_0033c080(Arg0Object_bc9956 *value)
{
  GT_LOAD_FN(Vcall_0033c080_1, GT_LOAD_P(Vtable_0033c080_obj1, ((LocalView_p2_b12_01_0033c080_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_74)(GT_LOAD_P(void, value->voidptr_b0), gt_u32_from_ptr(gen_code_0033dad0), value);
  GT_LOAD_FN(Vcall_0033c080_1, GT_LOAD_P(Vtable_0033c080_obj1, ((LocalView_p2_b12_01_0033c080_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_78)(GT_LOAD_P(void, value->voidptr_b0), gt_u32_from_ptr(gen_code_003407b0), value);
  GT_LOAD_FN(Vcall_0033c080_1, GT_LOAD_P(Vtable_0033c080_obj1, ((LocalView_p2_b12_01_0033c080_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_6c)(GT_LOAD_P(void, value->voidptr_b0), gt_u32_from_ptr(gen_code_00341eb8), value);
  return;
}
