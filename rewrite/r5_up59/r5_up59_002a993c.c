/* GT PSP EBOOT 0x002a993c - leaf helper */
#include "r5_up59.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up59_002a993c(u8 *source, GenObj_up59_arg1_5c4f79 *input, u32 *source_object, s32 *target_object)
{
  GenObj_up59_002a993c_ptr *node;
  if (input != 0)
  {
    node = (GenObj_up59_002a993c_ptr *) (source + up59_ptr_hash_off(input, *source_object));
    GT_STORE_P(node->f_0_ptr1 , input);
    node->f_4 = input->f_14;
    callee_894777_0026623c(((void *) node) + 8, source_object);
    if (((void *) (((void *) node) + 0xc)) != target_object)
    {
      callee_421647_00257ad8(((void *) node) + 0xc, *target_object);
      return;
    }
  }
  return;
}
