/* GT PSP EBOOT 0x003205fc - derive output size and index from an AT3 decoder frame */
#include "gen_bulk2_2c_p.h"

GenObj_2c_p_arg0_31e67e *gen_2c_p_003205fc(GenObj_2c_p_arg0_31e67e *output, GenObj_2c_p_arg1_268e25 *source)
{
  s32 base_offset;
  s32 computed_value;
  s32 stride;
  s32 block_count;
  u8 *source_payload;

  source_payload = (u8 *)source + 0x1c;
  gen_callee_003304e0(source_payload);
  base_offset = source->f_10;
  stride = source->f_8;
  block_count = source->f_14;
  computed_value = gen_callee_00320ae8(source);
  output->f_4 = computed_value;
  output->f_0 = base_offset + (stride * block_count);
  gen_callee_0033057c(source_payload);
  return output;
}
