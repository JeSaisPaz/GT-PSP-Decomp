/* GT PSP EBOOT 0x002a9b10 - construct one instruction object for a decoded opcode. */
#include "adhoc.h"

GtAdhocInstr *adhoc_instr_new(u32 opcode)
{
    GtAdhocString *str GT_SLOT_INIT;
    GtAdhocSymbolVec vec;
    GtAdhocObject *empty_holder GT_SLOT_INIT;
    u8 alloc_tmp[16];
    GtAdhocInstr *result;

    result = 0;
    switch (opcode) {
    case 0x00:
        result = gt_ctor_00(0u);
        break;
    case 0x01:
        result = gt_ctor_01();
        break;
    case 0x02:
        result = gt_ctor_02(&gt_holder_null_symbol_004f2fdc);
        break;
    case 0x03:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_03(&vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x04:
        result = gt_ctor_04(&gt_holder_nil_004f2fd0);
        break;
    case 0x05:
        result = gt_ctor_05(&gt_holder_nil_004f2fd0);
        break;
    case 0x06:
        result = gt_ctor_06(0u);
        break;
    case 0x07:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_07(&gt_holder_null_symbol_004f2fdc, &vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x08:
        result = gt_ctor_08();
        break;
    case 0x09:
        result = gt_ctor_09(0.0f);
        break;
    case 0x0A:
        gt_holder_copy_thunk(&empty_holder, &gt_holder_null_004f2ed8);
        result = gt_ctor_0a(&gt_holder_null_symbol_004f2fdc, (GT_PTR32(GtAdhocObject) *) &empty_holder);
        gt_holder_release(&empty_holder);
        return result;
    case 0x0B:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_0b(&vec, &gt_holder_null_symbol_004f2fdc,
                            &gt_holder_null_symbol_004f2fdc);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x0C:
        result = gt_ctor_0c(0u);
        break;
    case 0x0D:
        result = gt_ctor_0d(0u);
        break;
    case 0x0E:
        result = gt_ctor_0e(0u);
        break;
    case 0x0F:
        result = gt_ctor_0f(0u);
        break;
    case 0x10:
        result = gt_ctor_10(0u);
        break;
    case 0x11:
        result = gt_ctor_11(&gt_holder_null_symbol_004f2fdc);
        break;
    case 0x12:
        result = gt_ctor_12(0u);
        break;
    case 0x13:
        result = gt_ctor_13(0u);
        break;
    case 0x14:
        gt_holder_copy_thunk(&empty_holder, &gt_holder_null_004f2ed8);
        result = gt_ctor_14(&gt_holder_null_symbol_004f2fdc, (GT_PTR32(GtAdhocObject) *) &empty_holder);
        gt_holder_release(&empty_holder);
        return result;
    case 0x15:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_15(&vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x16:
        result = gt_ctor_16();
        break;
    case 0x17:
        result = gt_ctor_17();
        break;
    case 0x18:
        result = gt_ctor_18();
        break;
    case 0x19:
        result = gt_ctor_19(0u);
        break;
    case 0x1A:
        result = gt_ctor_1a();
        break;
    case 0x1B:
        result = gt_ctor_1b(3u);
        break;
    case 0x1C:
        result = gt_ctor_1c(&gt_holder_null_symbol_004f2fdc);
        break;
    case 0x1D:
        gt_string_from_cstr(&str, s_empty_0048bea4, alloc_tmp);
        result = gt_ctor_1d((GT_PTR32(GtAdhocString) *) &str);
        if (str != 0 &&
            GT_STRING_REP(str) != gt_adhoc_empty_rep_00570fd0 &&
            gt_atomic_add((char *)str - 4, -1) < 1) {
            gt_string_rep_destroy(GT_STRING_REP(str), alloc_tmp);
        }
        return result;
    case 0x1E:
        result = gt_ctor_1e(0u);
        break;
    case 0x1F:
        result = gt_ctor_1f();
        break;
    case 0x20:
        result = gt_ctor_20(0u);
        break;
    case 0x21:
        result = gt_ctor_21(&gt_holder_nil_004f2fd0);
        break;
    case 0x22:
        result = gt_ctor_22(&gt_holder_nil_004f2fd0);
        break;
    case 0x23:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_23(&vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x24:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_24(&vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x25:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_25(&vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x26:
        gt_symbol_vec_ctor_one(&vec, &gt_holder_null_symbol_004f2fdc);
        result = gt_ctor_26(&vec);
        gt_symbol_vec_destroy(&vec);
        return result;
    case 0x27:
        gt_string_from_cstr(&str, s_empty_0048bea4, alloc_tmp);
        result = gt_ctor_27((GT_PTR32(GtAdhocString) *) &str);
        if (str != 0 &&
            GT_STRING_REP(str) != gt_adhoc_empty_rep_00570fd0 &&
            gt_atomic_add((char *)str - 4, -1) < 1) {
            gt_string_rep_destroy(GT_STRING_REP(str), alloc_tmp);
        }
        return result;
    case 0x28:
        gt_holder_copy_thunk(&empty_holder, &gt_holder_null_004f2ed8);
        result = gt_ctor_28((GT_PTR32(GtAdhocObject) *) &empty_holder);
        gt_holder_release(&empty_holder);
        return result;
    case 0x29:
        gt_holder_copy_thunk(&empty_holder, &gt_holder_null_004f2ed8);
        result = gt_ctor_29((GT_PTR32(GtAdhocObject) *) &empty_holder);
        gt_holder_release(&empty_holder);
        return result;
    case 0x2A:
        result = gt_ctor_2a(0u);
        break;
    case 0x2B:
        result = gt_ctor_2b(0u, 0u);
        break;
    case 0x2C:
        result = gt_ctor_2c();
        break;
    case 0x2D:
        result = gt_ctor_2d(0u, 0u);
        break;
    case 0x2E:
        result = gt_ctor_2e(0u);
        break;
    case 0x2F:
        result = gt_ctor_2f();
        break;
    case 0x30:
        result = gt_ctor_30(&gt_holder_null_symbol_004f2fdc);
        break;
    case 0x31:
        result = gt_ctor_31(0u, 0u);
        break;
    case 0x32:
        result = gt_ctor_32(0u);
        break;
    case 0x33:
        result = gt_ctor_33();
        break;
    case 0x34:
        result = gt_ctor_34();
        break;
    case 0x35:
        result = gt_ctor_35();
        break;
    case 0x36:
        result = gt_ctor_36();
        break;
    case 0x37:
        result = gt_ctor_37(3u);
        break;
    case 0x38:
        result = gt_ctor_38();
        break;
    case 0x39:
        result = gt_ctor_39();
        break;
    case 0x3A:
        result = gt_ctor_3a(0u);
        break;
    case 0x3B:
        result = gt_ctor_3b(0u, 0u);
        break;
    case 0x3C:
        result = gt_ctor_3c(0u, 0u);
        break;
    case 0x3D:
        result = gt_ctor_3d();
        break;
    case 0x3E:
        result = gt_ctor_3e();
        break;
    case 0x3F:
        result = gt_ctor_3f(0u);
        break;
    case 0x40:
        result = gt_ctor_40(0u);
        break;
    case 0x41:
        result = gt_ctor_41(0u);
        break;
    case 0x42:
        result = gt_ctor_42();
        break;
    }
    return result;
}
