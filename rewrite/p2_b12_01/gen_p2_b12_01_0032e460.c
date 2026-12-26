/* GT PSP EBOOT 0x0032e460 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0032e460(Arg0Object_5f5451 *value)
{
  Frame_0032e460 frame;
  s32 state;
  value->u32_4 = 0;
  if ((-1) < ((s32) gen_data_004dcc84))
  {
    sceNetAdhocctlDelHandler_00476ee8(gen_data_004dcc84);
  }
  state = sceNetAdhocctlGetState_00476ef0(frame.slot_20);
  if (((-1) < state) && (frame.slot_20[0] != 0))
  {
    sceNetAdhocctlDisconnect_00476ed8();
  }
  FUN_0032e3e4(((void *) value) + 0x18);
  sceNetAdhocTerm_00476e40();
  return;
}
