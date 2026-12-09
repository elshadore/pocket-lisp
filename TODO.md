# TODO
The todo list for POCKET LISP

## V1
- [ ] Concept:
  rework the language to be more of a data processing language (python), than an embedded (lua) language.
  the language can still be embeddedable, but can come with a more powerful and encompassing vm.
  - streams
  - processes
  - async
  - powerful repl
  - libraries / modules
  linux style compilation in which these features can be disabled. and the language can be sandboxed.
  - immutable vectors (instead of conses)
  - data oriented
  
- [ ] remove allocator objects

- [ ] Unicode Strings and Characters (utf8)
  - [ ] fn, λ, lambda
  
- [ ] User Review of Macro

- [ ] Pretty Printing

- [ ] keyword arguments
  `(def foo (a b :key c d e)
      (print $"{a}, {b}, {c}, {d}, {e}"))`

- [ ] Emacs Mode Syntax Highlighting
  - basic syntax highlighter

- [ ] Small, Big, Symbol, Pools
  
- [ ] Memory Used
  - `(memory-used) -> 10000`
  - keep track of dynamically allocated memory count
  - also keep track of current pool usage
  
- [ ] better wrap function

- [ ] floats IEEE754
  - printing
  - parsing
  
- [ ] number parsing review
  
- [ ] functions
  - `(special-form? 'quote)`
  - `(special-forms) -> (quote lambda ...)`
  - `(function-args 'foo) -> 3`
  - `(function-arg-type) -> optional`
  - `(function-arg-options) -> 0`
  - `(function-arg-list 'square) -> (x)`
    - generate lambda lists for c functions
    - lambda list property? (for customization)
    
- [ ] rename pp-str
  - pp -> pretty-print
  - pp-str -> format-pretty
  - does format inherit *pretty-print*
  
- [ ] Testing Suite

- [ ] Document C Functions
- [ ] Documentation Properties
- [ ] README

- [ ] Full Code Review
  - Fug Bixes
  
## V2
- [ ] Rust Build
   - review `mlua` rust package
    
- [ ] Stream Objects

- [ ] stream for printing

- [ ] `let-if` `let-when`

- [ ] Think about blob endianness
  - control variable for endianness + system endianness
  
- [ ] Inputting and Outputting Bytecode
  - Compiling bytecode to a `.pkc` format.
  
- [ ] Immutable Vector Update
  - Move from cons cells to immutable vectors.
  
- [ ] Interpretter Objects

- [ ] STD Filesystem API
  - Files
    - read / write
    - tempfile
  - Directories
    - mkdir
  
- [ ] STD Shell Command / Process API
  - Async Command -> Process
  - Sync Command
    - `(shell "echo hello")`
- [ ] Seperation of std into multiple libraries (seperation in multiple files)
  - fs
  - system (shell)
  - math
  
- [ ] Big Numbers
  
- [ ] Namespaces / Modules / Packages
- [ ] Self-like Object System

- [ ] Read Common Lisp Standard
- [ ] `ecase`

- [ ] Emacs Mode
  - [ ] Syntax Highlighting
  - [ ] Identation
    - `(declare (indent 1))`
  - Connect to Lisp Server
  
- [ ] STD TCP/UDP
- [ ] STD JSON
- [ ] STD HTTP
- [ ] STD HTML
- [ ] STD ncurses

- [ ] If we call a Lisp function from withing the VM we should not use the C stack to create a new VM, but reuse the old one.

- [ ] Remove Libc

- [ ] Lexical Capture
  - [ ] Upvalues
  - [ ] Compiling Non Special Variables as Stack Variables
  - [ ] Need Eval to Work
  
- [ ] Async
  - [ ] Green Threads
  - [ ] Async Dynamic Scope
