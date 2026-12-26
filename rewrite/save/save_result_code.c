/* GT PSP EBOOT 0x00218B1C - map a SCE savedata error to the script enum. */
#include "save.h"

s32 save_result_code(void *instance)
{
    GtSaveUtilInstance *inst = (GtSaveUtilInstance *)instance;
    s32 err;

    save_thread_lock_wait_ptr(&inst->thread);
    err = inst->param.base.result;
    switch ((u32)err) {
    case 0x80110301u: return 3;
    case 0x80110302u: return 4;
    case 0x80110305u: return 7;
    case 0x80110306u: return 8;
    case 0x80110307u: return 9;
    case 0x80110308u: return 10;
    case 0x80110309u: return 12;
    case 0x8011030bu: return 11;
    case 0x80110341u: return 3;
    case 0x80110342u: return 4;
    case 0x80110344u: return 6;
    case 0x80110345u: return 7;
    case 0x80110347u: return 9;
    case 0x80110348u: return 10;
    case 0x8011034bu: return 11;
    case 0x80110381u: return 3;
    case 0x80110382u: return 4;
    case 0x80110383u: return 5;
    case 0x80110384u: return 6;
    case 0x80110385u: return 7;
    case 0x80110386u: return 8;
    case 0x80110388u: return 10;
    case 0x8011038bu: return 11;
    case 0x801103c1u: return 3;
    case 0x801103c2u: return 4;
    case 0x801103c5u: return 7;
    case 0x801103c6u: return 8;
    case 0x801103c7u: return 9;
    case 0x801103c8u: return 10;
    case 0x801103cbu: return 11;
    case 0u: return 0;
    case 1u: return 1;
    case 2u: return 2;
    default: return 13;
    }
}
