/* GT PSP EBOOT 0x0038c7c4 - clear eleven words */
#include "r7_script.h"

void script_clear_eleven_words_0038c7c4(R7ScriptBlock11 *block)
{
    block->word[0] = 0;
    block->word[1] = 0;
    block->word[2] = 0;
    block->word[3] = 0;
    block->word[4] = 0;
    block->word[5] = 0;
    block->word[6] = 0;
    block->word[7] = 0;
    block->word[8] = 0;
    block->word[10] = 0;
    block->word[9] = 0;
}
