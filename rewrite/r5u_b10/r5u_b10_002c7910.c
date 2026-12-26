/* GT PSP EBOOT 0x002c7910 - fill a system parameter block with region and mode values. */
#include "r5u_b10.h"

u32 r5u_b10_002c7910(void *context, R5uB10SysParams_002c7910 *params)
{
  s32 result;

  (void)context;
  r5u_callee_00332018(params, 0, 0x44);
  params->f_4 = r5u_b10_language_from_region(r5u_data_00565524);
  result = sceUtilityGetSystemParamInt(9, &params->f_8);
  if (result == 0)
  {
    params->f_0 = 0x44;
    params->f_c = (u32)r5u_callee_0032a314(1, 1);
    params->f_10 = (u32)r5u_callee_0032a314(1, 3);
    params->f_14 = (u32)r5u_callee_0032a314(1, 2);
    params->f_18 = (u32)r5u_callee_0032a314(1, 0);
    params->f_40 = 0;
    params->f_20 = 0;
    params->f_24 = 0;
    params->f_28 = 0;
    params->f_2c = 0;
    params->f_38 = 0;
  }
  return result == 0 ? 1u : 0u;
}
