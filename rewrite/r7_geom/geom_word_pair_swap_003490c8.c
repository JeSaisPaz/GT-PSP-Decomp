/* GT PSP EBOOT 0x003490c8 - swap two words at offsets 4 and 8 */
#include "r7_geom.h"

void geom_word_pair_swap_003490c8(R7GeomPair *pair)
{
  u32 word;
  word = pair->word_4;
  pair->word_4 = pair->word_8;
  pair->word_8 = word;
}
