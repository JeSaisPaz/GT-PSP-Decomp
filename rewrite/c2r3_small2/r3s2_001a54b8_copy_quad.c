/* GT PSP EBOOT 0x001a54b8 - copy a four-word block into +0xa0 unless the pointers are equal. */
#include "c2r3_small2.h"

void r3s2_001a54b8_copy_quad(R3QuadOwner *owner, const R3QuadWord *source)
{
    if (&owner->quad_a0 != source) {
        owner->quad_a0.word_00 = source->word_00;
        owner->quad_a0.word_0c = source->word_0c;
        owner->quad_a0.word_04 = source->word_04;
        owner->quad_a0.word_08 = source->word_08;
    }
}
