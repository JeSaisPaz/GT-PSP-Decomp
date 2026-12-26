/* GT PSP EBOOT 0x00215728 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00215728(u32 value, u8 *object2, u32 value3, void *value4, u8 *object5)
{
  u8 word;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  (void) value;
  if (object5 == 0)
  {
    object5 = gen_arru8_004a5d14;
  }
  aux_ptr = fn_str_config_movie_root_d310_00215698();
  offset = FUN_9c7e_00331f60(aux_ptr);
  delta = FUN_9c7e_00331f60(value4);
  distance = FUN_00331f60(object5);
  word = ((u32) ((offset + delta) + distance)) < value3;
  if (word)
  {
    *object2 = 0;
    FUN_003779ac(object2, aux_ptr);
    FUN_003779ac(object2, value4);
    FUN_003779ac(object2, object5);
  }
  return (u8) (word);
}
