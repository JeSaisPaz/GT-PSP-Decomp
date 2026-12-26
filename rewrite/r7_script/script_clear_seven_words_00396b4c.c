/* GT PSP EBOOT 0x00396b4c - clear seven words */
#include "r7_script.h"

void script_clear_seven_words_00396b4c(R7ScriptBlock7 *block)
{
    block->word[6] = 0;
    block->word[0] = 0;
    block->word[1] = 0;
    block->word[2] = 0;
    block->word[3] = 0;
    block->word[4] = 0;
    block->word[5] = 0;
}
