# TODO
The todo list for POCKET LISP

## V1
- [ ] allocator object instead of malloc

- [ ] remove macro types and instead have a macro property

- [ ] User Review of Macro

- [ ] function cloning
  - cfunction can be easily cloned
  - lisp function reference
  - PKVM should cache bytecode and atoms
  - PKFrame should cache function (we cache symbol, but there is an escape possiblity if we unset the symbol function)

- [ ] Pretty Printing

- [ ] function printing
  - `&<Function::0:OPTIONAL::(:doc "hello")>`
  
- [ ] keyword arguments
  `(def foo (a b :key c d e)
      (print $"{a}, {b}, {c}, {d}, {e}"))`

- [ ] `unwind-protect`
 - `(unwind-protect (error "foo")
        (print "hello")
        (print "world"))`
        
- [ ] make sure we are when calling a function keeping the stack capacity +1 for the return value
  - initialize capacities for frames, and stack in init

- [ ] Emacs Mode Syntax Highlighting
  - basic syntax highlighter

- [ ] Small, Big, Symbol, Pools
  
- [ ] Memory Used
  - `(memory-used) -> 10000`
  - keep track of dynamically allocated memory count
  - also keep track of current pool usage
  
- [ ] better wrap function

- [ ] Unicode Strings and Characters (utf8)
  - [ ] fn, λ, lambda
  
- [ ] integers should be pk_i32

- [ ] floats IEEE754
  - printing
  - parsing
  
- [ ] number parsing review
  
- [ ] remove printf
  - maybe not??

- [ ] Stream Objects

- [ ] stream for printing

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
  
- [ ] Rust Build
   - review `mlua` rust package
    
## V2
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
