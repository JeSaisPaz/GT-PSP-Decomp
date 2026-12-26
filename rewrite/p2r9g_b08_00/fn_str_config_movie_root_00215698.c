/* GT PSP EBOOT 0x00215698 - leaf helper */
#include "p2r9g_b08_00.h"
void *fn_str_config_movie_root_00215698(void)
{
  Frame_00215698 frame;
  if (GT_LOAD_P(void, gen_ptr_004f23cc) == 0)
  {
    GenStoreLE(frame.slot_90, 0, 4, GenLoadLE(gen_str_0048a350, 0, 4));
    GenStoreLE(frame.slot_8c, 0, 2, GenLoadLE(gen_str_0048a350, 4, 2));
    FUN_2d65_00332018(frame.slot_8a, 0, 0x7a);
    FUN_0029bfd0(frame.slot_90, 0x80, gen_str_004a5cf8);
    FUN_0033367c(gen_arru8_004f234c, 0x80, gen_arru8_004a5d0c, frame.slot_90);
    GT_STORE_P(gen_ptr_004f23cc , (void *) gen_arru8_004f234c);
  }
  return GT_LOAD_P(void, gen_ptr_004f23cc);
}
