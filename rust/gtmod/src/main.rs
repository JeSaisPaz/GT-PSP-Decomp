fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let (stdout, code) = gtmod::execute(&args);
    print!("{stdout}");
    std::process::exit(code);
}
