/* GT PSP EBOOT 0x00336480 - dispatch a packed mode descriptor with a size-dependent payload */
#include "gen_bulk2_2c_t.h"

typedef struct {
    u8 command[4];
    u8 tag;
} DispatchPacket_00336480;

void *gen_2c_t_00336480(void *context, GenObj_2c_t_arg1_cbb241 *descriptor)
{
  DispatchPacket_00336480 packet;
  u32 mode_code;
  u32 table_index;
  u32 operation_result;
  u32 payload_size;

  mode_code = (u32)descriptor->f_2;
  table_index = mode_code - 8;
  if ((7 < table_index) && ((table_index = 0, (mode_code - 0x10) < 0x38)))
  {
    table_index = (mode_code - 0x10) / 7;
  }
  operation_result = (u32)gen_callee_0031d894(descriptor);
  gen_callee_0031d7a0(packet.command);
  payload_size = 0x96;
  if (0x37 < (mode_code - 0x10))
  {
    payload_size = 0;
  }
  packet.tag = 0x4b;
  if (table_index != 0)
  {
    gen_callee_0031d7ac(packet.command, operation_result, 0x4b, payload_size, 0);
  }
  gen_callee_0031d5b8(context, table_index, (u8 *)descriptor + 4, packet.command, 0);
  return context;
}
