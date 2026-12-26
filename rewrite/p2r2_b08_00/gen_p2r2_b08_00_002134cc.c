/* GT PSP EBOOT 0x002134cc - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002134cc(s32 value, s32 value2)
{
  Frame_002134cc frame;
  s32 state;
  u32 *aux_ptr;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_data_004f2248 = 0;
      GT_STORE_P(gen_ptr_004f2244 , (GT_PTR32(void) *) gen_arru8_00570fdc);
      thunk_FUN_003304b0(gen_arru8_004f2250);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f2250);
    if (gen_data_004f2248 != 0)
    {
      FUN_af41_00257930(gen_data_004f2248);
    }
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_004f2244)) + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, gen_ptr_004f2244)) + (-4)), 0xffffffff), state < 1)))
    {
      FUN_0038142c(aux_ptr, frame.slot_20);
    }
  }
  return;
}
