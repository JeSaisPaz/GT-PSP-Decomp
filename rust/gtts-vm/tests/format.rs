mod common;

use common::*;
use gtts_vm::{Instruction, Operands, Opcode, Value, Vm, VmResult};

fn str_const(s: &str) -> Instruction {
    i(Opcode::StringConst, Operands::Symbol(s.to_string()))
}

fn nil_const() -> Instruction {
    i(Opcode::NilConst, Operands::None)
}

fn double_const(v: f64) -> Instruction {
    i(Opcode::DoubleConst, Operands::U64(v.to_bits()))
}

fn float_const(v: f32) -> Instruction {
    i(Opcode::FloatConst, Operands::U32(v.to_bits()))
}

fn run_format(fmt: &str, args: Vec<Instruction>) -> VmResult<Value> {
    let mut ins = vec![
        str_const(fmt),
        i(Opcode::AttributeEval, Operands::SymList(vec!["format".into()])),
    ];
    let nargs = args.len() as u32;
    ins.extend(args);
    ins.push(i(Opcode::Call, Operands::U32(nargs)));
    ins.push(return_value());
    let mut vm = Vm::new();
    run_root(&mut vm, frame(ins), &mut TestHost::default())
}

fn fmt_ok(fmt: &str, args: Vec<Instruction>) -> String {
    match run_format(fmt, args).unwrap() {
        Value::String(s) => s,
        other => panic!("expected string for format {:?}, got {:?}", fmt, other),
    }
}

#[test]
fn string_format_basic_nil_and_missing_args() {
    // EBOOT HString::format returns nil when called with zero arguments.
    assert_eq!(run_format("plain", vec![]).unwrap(), Value::Nil);
    assert_eq!(run_format("%d", vec![]).unwrap(), Value::Nil);
    assert_eq!(fmt_ok("%d", vec![int(5)]), "5");
    assert_eq!(fmt_ok("%d", vec![int(-5)]), "-5");
    assert_eq!(fmt_ok("%i", vec![int(255)]), "255");
    assert_eq!(fmt_ok("%s", vec![int(5)]), "5");
    assert_eq!(fmt_ok("%s", vec![int(-5)]), "-5");
    assert_eq!(fmt_ok("%s", vec![bool_const(true)]), "true");
    assert_eq!(fmt_ok("%s", vec![bool_const(false)]), "false");
    assert_eq!(fmt_ok("%s", vec![str_const("AB")]), "AB");
    assert_eq!(fmt_ok("%s", vec![str_const("")]), "");
    assert_eq!(fmt_ok("%s", vec![nil_const()]), "");
    assert_eq!(fmt_ok("%s %s", vec![str_const("a"), str_const("b")]), "a b");
    // Missing args read as empty string / numeric 0; extra args are ignored.
    assert_eq!(fmt_ok("%d %s", vec![int(7)]), "7 ");
    assert_eq!(fmt_ok("%d", vec![int(1), int(2)]), "1");
    assert_eq!(fmt_ok("%d%d", vec![int(1)]), "10");
    // Typed conversions: bool/string/wrong types to numeric.
    assert_eq!(fmt_ok("%d", vec![bool_const(true)]), "1");
    assert_eq!(fmt_ok("%d", vec![bool_const(false)]), "0");
    assert_eq!(fmt_ok("%d", vec![double_const(1.5)]), "1");
    assert_eq!(fmt_ok("%d", vec![str_const("x")]), "0");
    assert_eq!(fmt_ok("%d", vec![str_const("0x10")]), "16");
    assert_eq!(fmt_ok("%d", vec![nil_const()]), "0");
}

#[test]
fn string_format_flags_width_precision_and_strings() {
    assert_eq!(fmt_ok("%02d", vec![int(5)]), "05");
    assert_eq!(fmt_ok("%03d", vec![int(5)]), "005");
    assert_eq!(fmt_ok("%04d", vec![int(12)]), "0012");
    assert_eq!(fmt_ok("%3d", vec![int(5)]), "  5");
    assert_eq!(fmt_ok("%3d", vec![int(-5)]), " -5");
    assert_eq!(fmt_ok("%-3d", vec![int(5)]), "5  ");
    assert_eq!(fmt_ok("%+d", vec![int(5)]), "+5");
    assert_eq!(fmt_ok("%+d", vec![int(-5)]), "-5");
    assert_eq!(fmt_ok("% d", vec![int(5)]), " 5");
    assert_eq!(fmt_ok("%05d", vec![int(-5)]), "-0005");
    assert_eq!(fmt_ok("%5s", vec![str_const("ab")]), "   ab");
    assert_eq!(fmt_ok("%-5s", vec![str_const("ab")]), "ab   ");
    assert_eq!(fmt_ok("%.1s", vec![str_const("abcd")]), "a");
    assert_eq!(fmt_ok("%.0s", vec![str_const("abcd")]), "");
    assert_eq!(fmt_ok("%.3d", vec![int(5)]), "005");
    // Negative `*` width in EBOOT sets the plus flag (0x0029aa8c), not left alignment.
    assert_eq!(fmt_ok("%*d", vec![int(-3), int(5)]), " +5");
    assert_eq!(fmt_ok("%*d", vec![int(3), int(5)]), "  5");
    assert_eq!(fmt_ok("%.*s", vec![int(1), str_const("abcd")]), "a");
}

#[test]
fn string_format_radix_pointer_and_unsigned() {
    assert_eq!(fmt_ok("%u", vec![int(-5)]), "4294967291");
    assert_eq!(fmt_ok("%x", vec![int(5)]), "5");
    assert_eq!(fmt_ok("%x", vec![int(-5)]), "fffffffb");
    assert_eq!(fmt_ok("%X", vec![int(255)]), "FF");
    assert_eq!(fmt_ok("%08x", vec![int(255)]), "000000ff");
    assert_eq!(fmt_ok("%08X", vec![int(0xabcd)]), "0000ABCD");
    assert_eq!(fmt_ok("%lx", vec![int(-5)]), "fffffffffffffffb");
    assert_eq!(fmt_ok("%lX", vec![int(255)]), "FF");
    assert_eq!(fmt_ok("%p", vec![int(5)]), "0x5");
    assert_eq!(fmt_ok("%p", vec![int(-5)]), "0xfffffffb");
    assert_eq!(fmt_ok("%#x", vec![int(255)]), "0xff");
    assert_eq!(fmt_ok("%#X", vec![int(255)]), "0XFF");
    assert_eq!(fmt_ok("%#o", vec![int(8)]), "010");
    assert_eq!(fmt_ok("%x", vec![bool_const(true)]), "1");
    assert_eq!(fmt_ok("%x", vec![str_const("x")]), "0");
}

#[test]
fn string_format_fixed_point_t() {
    assert_eq!(fmt_ok("%.1t", vec![int(5)]), "0.5");
    assert_eq!(fmt_ok("%.1t", vec![int(-5)]), "-0.5");
    assert_eq!(fmt_ok("%.1t", vec![int(12)]), "1.2");
    assert_eq!(fmt_ok("%.1t", vec![int(255)]), "25.5");
    assert_eq!(fmt_ok("%.2t", vec![int(5)]), "0.05");
    assert_eq!(fmt_ok("%.2t", vec![int(-5)]), "-0.05");
    assert_eq!(fmt_ok("%.2t", vec![int(255)]), "2.55");
    assert_eq!(fmt_ok("%.1t", vec![bool_const(true)]), "0.1");
    assert_eq!(fmt_ok("%.1t", vec![nil_const()]), "0.0");
    assert_eq!(fmt_ok("%.0t", vec![int(5)]), "5");
    assert_eq!(fmt_ok("%t", vec![int(-5)]), "-5");
    assert_eq!(fmt_ok("%6.1t", vec![int(5)]), "   0.5");
    assert_eq!(fmt_ok("%-6.1t", vec![int(5)]), "0.5   ");
}

#[test]
fn string_format_percent_and_unknown_conversions() {
    assert_eq!(fmt_ok("100%% %d", vec![int(5)]), "100% 5");
    assert_eq!(fmt_ok("%%", vec![int(1)]), "%");
    assert_eq!(fmt_ok("%q", vec![int(5)]), "q");
    assert_eq!(fmt_ok("%q%d", vec![int(5)]), "q5");
    assert_eq!(fmt_ok("%05q", vec![int(5)]), "05q");
    assert_eq!(fmt_ok("a%", vec![int(1)]), "a");
}

#[test]
fn string_format_floats_and_double_to_string() {
    assert_eq!(fmt_ok("%f", vec![int(5)]), "5.000000");
    assert_eq!(fmt_ok("%f", vec![int(-5)]), "-5.000000");
    assert_eq!(fmt_ok("%.1lf", vec![int(5)]), "5.0");
    // The EBOOT power-table digit loop truncates through 1.499999...:
    // these are the values observed from the recompiled oracle.
    assert_eq!(fmt_ok("%f", vec![double_const(1.5)]), "1.499999");
    assert_eq!(fmt_ok("%.1lf", vec![double_const(1.5)]), "1.4");
    assert_eq!(fmt_ok("%.2f", vec![double_const(1.5)]), "1.49");
    assert_eq!(fmt_ok("%.2f", vec![double_const(0.5)]), "0.49");
    assert_eq!(fmt_ok("%.2f", vec![double_const(3.14159)]), "3.14");
    assert_eq!(fmt_ok("%.2f", vec![double_const(-3.14159)]), "-3.14");
    assert_eq!(fmt_ok("%f", vec![double_const(5.0)]), "5.000000");
    assert_eq!(fmt_ok("%s", vec![float_const(1.5)]), "1.49999999");
    assert_eq!(fmt_ok("%s", vec![double_const(1.5)]), "1.4999999999999999");
    assert_eq!(fmt_ok("%s", vec![double_const(0.5)]), "0.4999999999999999");
    assert_eq!(fmt_ok("%s", vec![double_const(0.1)]), "0.1000000000000000");
    assert_eq!(fmt_ok("%s", vec![double_const(3.14159)]), "3.1415899999999998");
    assert_eq!(fmt_ok("%s", vec![double_const(0.25)]), "0.2499999999999999");
    assert_eq!(fmt_ok("%g", vec![int(5)]), "5.000000");
    assert_eq!(fmt_ok("%g", vec![int(12)]), "12.000000");
    assert_eq!(fmt_ok("%g", vec![int(-5)]), "-5.000000");
    assert_eq!(fmt_ok("%g", vec![double_const(1.5)]), "1.499999");
    assert_eq!(fmt_ok("%g", vec![bool_const(true)]), "1.000000");
    assert_eq!(fmt_ok("%g", vec![bool_const(false)]), "0.000000");
    assert_eq!(fmt_ok("%.1g", vec![int(5)]), "5.0");
    assert_eq!(fmt_ok("%.1g", vec![int(-5)]), "-5.0");
    assert_eq!(fmt_ok("%.1g", vec![int(12)]), "12.0");
    assert_eq!(fmt_ok("%.1g", vec![int(255)]), "255.0");
    assert_eq!(fmt_ok("%.1g", vec![bool_const(true)]), "1.0");
    assert_eq!(fmt_ok("%.1g", vec![bool_const(false)]), "0.0");
    assert_eq!(fmt_ok("%.1g", vec![double_const(1.5)]), "1.4");
    assert_eq!(fmt_ok("%.2e", vec![double_const(1234.0)]), "1.23e+03");
    assert_eq!(fmt_ok("%.2E", vec![double_const(0.00125)]), "1.24E-03");
}
