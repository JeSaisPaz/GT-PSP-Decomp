/* GT PSP EBOOT 0x002a98bc - leaf helper */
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

u32 r5_up59_002a98bc(u8 *source, s32 *source_object, GenObj_up59_arg2_5c4f79 *input, u32 *target_object)
{
  GenObj_up59_002a98bc_ptr *node;
  if (input != 0)
  {
    node = (GenObj_up59_002a98bc_ptr *) (source + up59_ptr_hash_off(input, *target_object));
    if (input != GT_LOAD_P(void, node->f_0))
    {
      return 0;
    }
    if (node->f_4 != input->f_14)
    {
      return 0;
    }
    if ((*target_object) == node->f_8)
    {
      if (source_object == (&node->f_c))
      {
        return 1;
      }
      callee_10fe37_00257ad8(source_object, node->f_c);
      return 1;
    }
  }
  return 0;
}
