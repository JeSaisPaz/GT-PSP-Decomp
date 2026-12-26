/* GT PSP EBOOT 0x00062388 - clear first word of an object */
#include "r1b_leaves.h"

void r1b_first_word_clear_00062388(R1bFirstWord *self)
{
    self->value = 0;
}
