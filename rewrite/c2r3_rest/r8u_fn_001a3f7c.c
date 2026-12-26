/* GT PSP EBOOT 0x001a3f7c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a2ea4(void * p0);
extern void r8u_call_001a2ef0(void * p0, u32 p1);
extern void r8u_call_001a2f84(void * p0, u32 p1);
extern u32 r8u_call_001a3024(void * p0, void * p1);
extern u32 r8u_call_001a317c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern u8 r8u_data_004a0f34[];
extern u8 r8u_data_004a0fa4[];

void r8u_fn_001a3f7c(R8uV001a3f7c_3 * value, u32 value2)
{
    u32 self_word;                          /* sp+0 */
    u32 holder;                             /* sp+4, sp+12 */
    u32 word;                               /* sp+8 */
    GT_PTR32(R8uV001a3f7c_1) target = 0;    /* sp+16 */
    u32 returned;                           /* sp+20 */
    u32 arguments[2];                       /* sp+24 */
    R8uV001a3f7c_1 *object;

    if (r8u_call_001a317c(value) == 0 || r8u_call_001a2ea4(value) == 2) {
        return;
    }
    r8u_call_001a3024(&target, value);
    object = GT_LOAD_P(R8uV001a3f7c_1, target);
    if (object != 0) {
        r8u_vcfn_001a3f7c_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3f7c_2, object->f_0)->f_1b8), object);
        object = GT_LOAD_P(R8uV001a3f7c_1, target);
        if (object == 0) {
            r8u_call_00257b7c(r8u_data_004a0fa4);
        }
        r8u_vcfn_001a3f7c_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3f7c_0, object->f_0)->f_19c), object);
    }
    if (value->f_30 != 0) {
        r8u_call_00272aa0(&returned);
        r8u_call_00272aa0(&arguments[0]);
        r8u_call_00272aa0(&arguments[1]);
        word = value2;
        r8u_call_00257ab8(&holder, &word);
        r8u_call_00257ad8(&arguments[0], holder);
        r8u_call_002579ec(&holder);
        self_word = gt_u32_from_ptr(value);
        r8u_call_00257ab8(&holder, &self_word);
        r8u_call_00257ad8(&arguments[1], holder);
        r8u_call_002579ec(&holder);
        object = GT_LOAD_P(R8uV001a3f7c_1, value->f_30);
        if (object == 0) {
            r8u_call_00257b7c(r8u_data_004a0f34);
        }
        r8u_vcfn_001a3f7c_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a3f7c_0, object->f_0)->f_cc), object, &returned, 2, arguments);
        r8u_call_002579ec(&arguments[1]);
        r8u_call_002579ec(&arguments[0]);
        r8u_call_002579ec(&returned);
    }
    r8u_call_001a2ef0(value, 2);
    r8u_call_001a2f84(value, 0);
    r8u_call_002579ec(&target);
}
