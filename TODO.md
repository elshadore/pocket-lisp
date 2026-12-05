# TODO
The todo list for POCKET LISP

## V1
- [ ] .pkd
  - read mode enable/disable reader macros (for .pkd)
  - [ ] data read mode should disallow packed conses `(a . b)`
  
- [ ] rename parse to parse-expr and parse-list to parse-exprlist

- [ ] el-or
  - `(el-or '(1 2 3) 10) -> nil`
  - `(car-or x)`
  - `(cdr-or x)`

- [ ] lambda properties
  - `(lambda () :doc "hello" :macro true (+ 1 2 3 4))`
  
- [ ] remove macro types and instead have a macro property

- [ ] manual `gc_collect` pocket.h function
  - `(gc-collect)` lisp variant
  
- [ ] functions
  - `(special-form? 'quote)`
  - `(special-forms) -> (quote lambda ...)`
  - `(function-args 'foo) -> 3`
  - `(function-arg-type) -> optional`
  - `(function-arg-options) -> 0`
  - `(function-arg-list 'square) -> (x)`
    - generate lambda lists for c functions
    - lambda list property? (for customization)
    
- [ ] function printing
  - `&<Function::0:OPTIONAL::(:doc "hello")>`
  
- [ ] move documentation, function-documentation, variable-documentation, ect. to c, and pocket.h

- [ ] User Review of Macro
- [ ] User Review of wether we are allocating too much on the stack in the bytecode VM
   - i.e we are not popping temp values
  
- [ ] Object on Function &<Object:Special-Form-Marker::(:doc "This is quote o algo.")>
- [ ] `and` and `or` function variants
  - `(apply 'and '(1 2 3 4 nil 5 6 7))`
  
- [ ] Pretty Printing

- [ ] Variables
  - number printing style
    - decimal
    - octal
    - hexadecimal
  - gc enabled
  - pretty printing
  
- [ ] floats
  - printing
  - parsing
  
- [ ] Small, Big, Symbol, Pools
  
- [ ] Memory Used
  - `(memory-used) -> 10000`
  - keep track of dynamically allocated memory count
  - also keep track of current pool usage
  
- [ ] integers should be pk_i32

- [ ] Document C Functions
- [ ] Documentation Properties
- [ ] README

- [ ] Full Code Review
  - Fug Bixes
  
- [ ] Emacs Mode Syntax Highlighting
  - basic syntax highlighter

- [ ] `unwind-protect`

- [ ] keyword arguments
  `(def foo (a b :key c d e)
      (print $"{a}, {b}, {c}, {d}, {e}"))`

- [ ] Environment Letting (with Objects)
  - `(let-environment (var-object fun-object) ...)`
  
- [ ] Rust Build
   - review `mlua` rust package
   
- [ ] better wrap function

- [ ] Testing Suite

- [ ] Unicode Strings and Characters (utf8)
  - [ ] fn, λ, lambda
  
## V2
- [ ] `let-if` `let-when`

- [ ] Think about blob endianness
  - control variable for endianness + system endianness
  
- [ ] Inputting and Outputting Bytecode
  - Compiling bytecode to a `.pkc` format.
  
- [ ] Immutable Vector Update
  - Move from cons cells to immutable vectors.
- [ ] Interpretter Objects

- [ ] Stream Objects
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
- [ ] Full Float Parsing and Printing
  - [ ] Parsing
  - [ ] Printing
- [ ] Vectors, Matrices, and Quaternions
  
- [ ] Namespaces / Modules / Packages
- [ ] Self-like Object System

- [ ] Read Common Lisp Standard
- [ ] `ecase`
- [ ] Error Stack Trace
 - debug-trace variable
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
- [ ] dragon game
  an example videogame
