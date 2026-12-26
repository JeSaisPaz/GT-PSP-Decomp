/* GT PSP EBOOT 0x003760a8 - leaf helper */
#include "p2_b13_01.h"
s32 gen_p2_b13_01_003760a8(Arg0Object_46e3bd *value)
{
  u32 result;
  s32 offset;
  LocalView_p2_b13_01_003760a8_ptr *object_ptr;
  s32 state;
  state = value->s32_37c;
  result = sceKernelCpuSuspendIntr_00476888();
  offset = GenSrem(state, 0x20);
  object_ptr = (void *) gen_arru32_0056ed1c;
  do
  {
    if (state == ((u32 *) object_ptr)[offset + 0x21])
    {
      ((u32 *) object_ptr)[offset + 0x21] = 0;
      ((u32 *) object_ptr)[offset + 1] = 0;
      sceKernelCpuResumeIntr_004768a8(result);
      return state;
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b13_01_003760a8_ptr, object_ptr->ptr_0);
  }
  while (object_ptr != 0);
  sceKernelCpuResumeIntr_004768a8(result);
  return -1;
}
