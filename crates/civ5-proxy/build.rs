fn main() {
    let manifest_dir = std::env::var("CARGO_MANIFEST_DIR").unwrap();
    let def_path = std::path::Path::new(&manifest_dir).join("msimg32.def");
    println!("cargo:rerun-if-changed={}", def_path.display());

    let target = std::env::var("TARGET").unwrap_or_default();
    if target.contains("windows-gnu") {
        // MinGW / lld-gnu accepts a .def file directly as a linker input
        println!("cargo:rustc-cdylib-link-arg={}", def_path.display());
    } else if target.contains("windows-msvc") {
        println!("cargo:rustc-cdylib-link-arg=/DEF:{}", def_path.display());
    }
}
