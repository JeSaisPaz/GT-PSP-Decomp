/* GT PSP EBOOT 0x00268258 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00268258(s32 value, s32 value2)
{
  Frame_00268258 frame;
  s32 state;
  u32 *aux_ptr;
  u8 *gen_ptr_004fb348_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_004fb348);
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_0028e114(gen_arru32_004fb34c, gen_str_004ac6ec, 0x18, gen_code_00267f48, gen_code_0026b4cc, gen_code_00267f6c);
      FUN_2b5e_00381eb8(gen_arru32_004fb348, gen_arru8_0048addc, frame.slot_1f);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    aux_ptr = (void *) (gen_ptr_004fb348_bytes + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (gen_ptr_004fb348_bytes + (-4)), 0xffffffff), state < 1)))
    {
      FUN_0038142c(aux_ptr, &frame.slot_20);
    }
  }
  return;
}
