/* GT PSP EBOOT 0x000EB448 - install the default penalty block and clear its set flag. */
#include "race.h"

void race_parameter_penalty_reset(u8 *block)
{
    race_parameter_penalty_defaults(block);
    block[0x92] = 0;
}
