/* GT PSP EBOOT 0x002c8704 - construct and initialize the system manager object. */
#include "r5u_b10.h"

void r5u_b10_002c8704(R5uB10Mgr_002c8704 *manager, s32 mode, s32 third_value, s32 fourth_value, const char *source)
{
  s32 language;

  r5u_callee_00330888(manager->f_60);
  r5u_callee_002c8640(manager);
  manager->f_94 = -1;
  manager->f_90 = 0;
  language = (s32)r5u_b10_language_from_region(r5u_data_00565524);
  manager->f_9c = language;
  sceUtilityGetSystemParamInt(9, &manager->f_a0);
  manager->f_98 = 0x2c4;
  manager->f_a4 = r5u_callee_0032a314(5, 1);
  manager->f_a8 = r5u_callee_0032a314(1, 2);
  manager->f_ac = r5u_callee_0032a314(1, 1);
  manager->f_b0 = r5u_callee_0032a314(6, 0);
  manager->f_2d4 = third_value;
  manager->f_d0 = fourth_value;
  manager->f_cc = mode;
  if (mode == 1)
  {
    r5u_callee_00378830(manager->f_d4, source, 0x200);
    manager->f_d4[0x1ff] = 0;
  }
  manager->f_31c = 0;
  manager->f_2d8 = 0;
  manager->f_2dc = 0;
  GT_LOAD_FN(GtFn_R5uB10MgrVt_002c8704_f_1c, GT_LOAD_P(R5uB10MgrVt_002c8704, manager->f_0)->f_1c)(manager);
  manager->f_8c = 1;
  r5u_callee_00330b24(manager->f_60);
}
