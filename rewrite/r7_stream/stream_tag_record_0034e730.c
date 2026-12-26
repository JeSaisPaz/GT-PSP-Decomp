/* GT PSP EBOOT 0x0034e730 - stamp the top byte of seven tagged record words */
#include "r7_stream.h"

void stream_tag_record_0034e730(R7StreamTaggedRecord *record)
{
    record->word[6] = (record->word[6] & 0xffffffu) | 0x0b000000u;
    record->word[0] = (record->word[0] & 0xffffffu) | 0x54000000u;
    record->word[1] = (record->word[1] & 0xffffffu) | 0x55000000u;
    record->word[2] = (record->word[2] & 0xffffffu) | 0x58000000u;
    record->word[3] = (record->word[3] & 0xffffffu) | 0x56000000u;
    record->word[4] = (record->word[4] & 0xffffffu) | 0x57000000u;
    record->word[5] = (record->word[5] & 0xffffffu) | 0x5b000000u;
}
