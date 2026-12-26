/* GT PSP EBOOT 0x002a9700 - leaf helper */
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

void r5_up59_002a9700(u8 *source, GenObj_up59_arg1_5c4f79 *input, u32 *source_object)
{
  GenFrame_002a9700 frame;
  GenObj_up59_002a9700_ptr *node;
  if (input != 0)
  {
    node = (GenObj_up59_002a9700_ptr *) (source + up59_ptr_hash_off(input, *source_object));
    if (((((void *) input) == GT_LOAD_P(void, node->f_0_ptr)) && (node->f_4 == input->f_14)) && ((*source_object) == node->f_8))
    {
      node->f_0 = 0;
      node->f_4 = 0;
      callee_a2ad32_0026623c(&node->f_8, gen_arrs32_004f2fdc);
      callee_f61331_00259414(frame.f_20, gen_arrs32_004f2ed8);
      if (((void *) (((void *) node) + 0xc)) != frame.f_20)
      {
        callee_421647_00257ad8(((void *) node) + 0xc, frame.f_20[0]);
      }
      callee_5725f3_002579ec(frame.f_20);
    }
  }
  return;
}
