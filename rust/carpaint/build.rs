fn main() {
    let xatlas = "../../third_party/xatlas";
    println!("cargo:rerun-if-changed={xatlas}");
    println!("cargo:rerun-if-changed=src/xatlas.cpp");
    let mut cc = cc::Build::new();
    cc.cpp(true).std("c++14").include(xatlas).file(format!("{xatlas}/xatlas.cpp")).file("src/xatlas.cpp").warnings(false);
    // With one thread it needs nothing of the C++ library, which Windows does not have.
    cc.define("XA_MULTITHREADED", "0").cpp_link_stdlib(None);
    // Without optimisation GCC 15 turns on checks that call into that library.
    cc.define("_GLIBCXX_NO_ASSERTIONS", None);
    for flag in ["-fno-exceptions", "-fno-rtti", "-fno-threadsafe-statics"] {
        cc.flag_if_supported(flag);
    }
    cc.compile("xatlas");
}
