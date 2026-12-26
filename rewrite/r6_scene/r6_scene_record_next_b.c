/* GT PSP EBOOT 0x0031dc64 - return the address just past a length-prefixed record. */
#include "r6_scene.h"

u8 *r6_scene_record_next_b(R6SceneLengthRecord *rec)
{
    return (u8 *)rec + 4 + rec->length;
}
