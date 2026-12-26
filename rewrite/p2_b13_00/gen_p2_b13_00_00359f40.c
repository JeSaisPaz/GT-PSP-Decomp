/* GT PSP EBOOT 0x00359f40 - leaf helper */
#include "p2_b13_00.h"
void *gen_p2_b13_00_00359f40(void *value, Arg1Object_504053 *object2)
{
  Frame_00359f40 frame;
  u32 result;
  s32 state;
  s32 status;
  FUN_00359e48();
  gen_data_0056a134 = sceKernelCpuSuspendIntr_00476888();
  result = gen_data_0056a120;
  thunk_FUN_0035c804(GT_LOAD_P(void, object2->voidptr_0), 1);
  gen_data_0056a120 = object2->u32_0;
  fn_str_lc_ctype_196f_003584b0(frame.slot_2c, object2);
  state = FUN_0046fe84(frame.slot_2c, gen_arru8_004b17cc);
  if (state != 0)
  {
    FUN_00375794(0, GT_LOAD_P(u8, frame.slot_2c[0]));
  }
  if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00573498) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), status < 1)))
  {
    thunk_FUN_fc43_00360654(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), frame.slot_30);
  }
  sceKernelCpuResumeIntr_004768a8(gen_data_0056a134);
  FUN_0035814c(value, result);
  return value;
}
