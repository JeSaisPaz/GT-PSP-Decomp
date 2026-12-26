/* GT PSP EBOOT 0x0034e84c - clear eight words */
#include "r7_stream.h"

void stream_clear_record8_0034e84c(R7StreamRecord8 *record)
{
    record->word[7] = 0;
    record->word[0] = 0;
    record->word[1] = 0;
    record->word[2] = 0;
    record->word[3] = 0;
    record->word[4] = 0;
    record->word[5] = 0;
    record->word[6] = 0;
}
