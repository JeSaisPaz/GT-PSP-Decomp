/* GT PSP EBOOT 0x0033d288 - prepare and enqueue a header packet for the receiver */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033d288(GenObj_33_a_nt_arg0_d3c050 *object, GenObj_33_a_nt_arg1_a63f05 *operation)
{
  u8 packet[48] __attribute__((aligned(16)));
  u8 result;
  void *buffer_handle;
  GenObj_33_a_nt_0033d288_tmp2 *header;
  void *queue_entry;

  header = GT_LOAD_P(GenObj_33_a_nt_0033d288_tmp2, operation->f_0);
  gen_callee_00305f98(packet);
  buffer_handle = gen_callee_0030579c();
  gen_callee_00305528(buffer_handle, packet);
  gen_callee_00305298((u8 *)header + 0x10, packet);
  gen_callee_003049a8(header, 0x100, ((u8) (s8)object->f_ac));
  result = GT_LOAD_FN(GenVfn_0033d288_1, GT_LOAD_P(GenVt_0033d288_object, object->f_0)->f_98)(object);
  header->f_38 = result;
  queue_entry = gen_callee2_00304998(header, ((u8) (s8)object->f_ac));
  gen_callee_0033b7cc(queue_entry, (u8 *)object + 0xbb8);
  gen_callee_00305290(packet);
  return;
}
