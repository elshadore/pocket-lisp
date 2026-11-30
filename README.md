# Pocket Lisp

⚠️ This project is currently under development and not yet finished ⚠️

Pocket Lisp in an embeddable Lisp Virtual Machine designed for scripting and automation. It can be used to extend or embed into other programs and applications, with a simple, easy to use, LUA-like, C api. Pocket Lisp is heavily inspired from Emacs Lisp and takes as Lisp-2 design (seperate namespaces for variables and functions).

# Build Options

- `build.zig`

  Run `zig build run` in the command line to build to test REPL.
  *Note to developers*. When developing Pocket Lisp build with zig as this regenerates the lisp sources.
  
- `all/pocket_all.c`

  Simply `#include all/pocket_all.c` into a c source file and compile with your favourite c compiler.

- `CMake`
  
  A CMakeLists.txt is provided for building with CMake. Nothing else to say really...
