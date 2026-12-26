/* GT PSP EBOOT 0x0003a534 - Return a course label from a code or string argument. */
/* gt-local-literal: fallback bytes are copied locally, never passed by address */
#include "specdb.h"

void mspecdb_get_course_label(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u32 type_id;
        u32 is_type;
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        type_id = spec_vm_type_id();
        is_type = spec_vm_is_type(obj, type_id);
        if (!is_type) {
            char buf[256];
            static const char fallback[15] = "no such course";
            u32 i;
            u64 code;
            for (i = 0; i < 15; i++)
                buf[i] = fallback[i];
            gt_memset(buf + 15, 0, 0xf1);
            obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
            if (obj == NULL) {
                spec_vm_assert(s_HObject_00497d48);
                return;
            }
            code = SPEC_HV_TO_U64(obj);
            specdb_core_code_to_name((u32)code, (u32)(code >> 32), buf, 0x100);
            specdb_ret_string(ret, buf);
        } else {
            spec_vm_assign_ref(ret, obj);
        }
    }
}
