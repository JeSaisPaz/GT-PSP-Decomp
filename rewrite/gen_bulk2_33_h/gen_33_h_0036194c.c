/* GT PSP EBOOT 0x0036194c - forward setup calls for a resource and return its handle */
#include "gen_bulk2_33_h.h"

void *gen_33_h_0036194c(void *resource_handle, s32 object_offset, void *buffer_pointer)
{
  gen_callee_00358450(resource_handle, (u32)(object_offset + 0x6c));
  gen_callee2_003591e0((u32)(object_offset + 0x6c), buffer_pointer);
  gen_callee2_0036134c(object_offset, 1);
  return resource_handle;
}
