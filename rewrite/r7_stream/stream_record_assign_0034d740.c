/* GT PSP EBOOT 0x0034d740 - fill four fields of a stream record */
#include "r7_stream.h"

void stream_record_assign_0034d740(R7StreamRecord *record, u32 field_a, u32 field_b, u32 field_c, u32 field_d)
{
    record->word_c = field_d;
    record->word_10 = field_a;
    record->word_4 = field_b;
    record->word_8 = field_c;
}
