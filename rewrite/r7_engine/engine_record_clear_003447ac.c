/* GT PSP EBOOT 0x003447ac - clear word and trailing byte of record */
#include "r7_engine.h"

void engine_record_clear_003447ac(R7EngineRecord *record)
{
  record->byte_4 = 0;
  record->word_0 = 0;
}
