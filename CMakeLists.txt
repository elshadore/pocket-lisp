cmake_minimum_required(VERSION 3.16)
project(pocket-lisp C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(POCKET_SRC
    src/pocket_array.c
    src/pocket_atom.c
    src/pocket_blob.c
    src/pocket_call.c
    src/pocket_compiler.c
    src/pocket_core.c
    src/pocket_env.c
    src/pocket_eval.c
    src/pocket_frame.c
    src/pocket_fs.c
    src/pocket_function.c
    src/pocket_gc.c
    src/pocket_generic.c
    src/pocket_hashmap.c
    src/pocket_ident.c
    src/pocket_immortal.c
    src/pocket_jmp.c
    src/pocket_list.c
    src/pocket_macro.c
    src/pocket_math.c
    src/pocket_mem.c
    src/pocket_number.c
    src/pocket_object.c
    src/pocket_print.c
    src/pocket_pretty.c
    src/pocket_properties.c
    src/pocket_parser.c
    src/pocket_stack.c
    src/pocket_std.c
    src/pocket_destroy.c
    src/pocket_doc.c
    src/pocket_dsb.c
    src/pocket_string.c
    src/pocket_strsub.c
    src/pocket_symbol.c
    src/pocket_keyword.c
    src/pocket_text.c
    src/pocket_throw.c
    src/pocket_trace.c
    src/pocket_user.c
    src/pocket_utils.c
    src/pocket_vm.c
    src/pocket_writer.c
)

add_library(pocket ${POCKET_SRC})
target_include_directories(pocket
    PUBLIC include
    PRIVATE src repl .
)
target_compile_options(pocket PRIVATE -Wall -Wextra -Wconversion -Werror)
target_compile_definitions(pocket PRIVATE $<$<CONFIG:Debug>:PK_CFLAG_DEBUG>)
target_link_libraries(pocket PUBLIC m)

add_library(pocket_shared SHARED ${POCKET_SRC})
target_include_directories(pocket_shared
    PUBLIC include
    PRIVATE src repl .
)
target_compile_options(pocket_shared PRIVATE -Wall -Wextra -Wconversion -Werror -fvisibility=hidden)
target_compile_definitions(pocket_shared PRIVATE PK_CFLAG_SHARED $<$<CONFIG:Debug>:PK_CFLAG_DEBUG>)
target_link_libraries(pocket_shared PUBLIC m)
set_target_properties(pocket_shared PROPERTIES OUTPUT_NAME pocket)

add_executable(pocket_repl repl/repl.c)
target_link_libraries(pocket_repl PRIVATE pocket)
target_include_directories(pocket_repl PRIVATE src repl .)
target_compile_options(pocket_repl PRIVATE -Wall -Wextra -Wconversion -Werror)
target_compile_definitions(pocket_repl PRIVATE $<$<CONFIG:Debug>:PK_CFLAG_DEBUG>)
set_target_properties(pocket_repl PROPERTIES OUTPUT_NAME pocket)
