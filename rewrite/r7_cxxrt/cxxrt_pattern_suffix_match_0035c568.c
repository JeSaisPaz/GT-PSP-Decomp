/* GT PSP EBOOT 0x0035c568 - suffix match of a pattern against a text buffer */
#include "r7_cxxrt.h"

u32 cxxrt_pattern_suffix_match_0035c568(const s8 *text, s32 text_length, GT_PTR32(const s8) const *pattern_slot)
{
    const s8 *pattern_value;
    const CxxPatternHeader *header;
    const s8 *pattern;
    u32 n;
    u32 m;
    u32 count;
    u32 index;
    u8 matched;
    s8 text_byte;
    s8 pattern_byte;
    const s8 *pat_cursor;
    const s8 *text_cursor;
    s32 i;

    pattern_value = GT_LOAD_P(const s8, *pattern_slot);
    header = (const CxxPatternHeader *)(const void *)(pattern_value - 0xc);
    pattern = header->bytes;
    n = (u32)text_length - 1u;
    m = (u32)header->length - 1u;
    count = n < m ? n : m;
    matched = 1;
    if (count != 0u) {
        pat_cursor = pattern + (s32) m;
        index = 0;
        text_cursor = text;
        do {
            pattern_byte = *pat_cursor;
            index++;
            pat_cursor--;
            matched = (pattern_byte == *text_cursor);
            m--;
            if (count == index)
                break;
            text_cursor = text + index;
        } while (matched != 0);
    }
    text_byte = text[(s32) count];
    if (m != 0u && matched != 0u) {
        pat_cursor = pattern + (s32) m;
        for (i = 0; ; i++) {
            pattern_byte = *pat_cursor;
            pat_cursor--;
            matched = (pattern_byte == text_byte);
            if ((s32)(m - 1u) == i)
                break;
            if (matched == 0)
                return (u8) (0);
        }
    }
    if (text_byte < 1)
        return (u8) (matched);
    return (u8) ((u8)(matched & (pattern[0] <= text_byte)));
}
