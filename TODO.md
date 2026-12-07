# TODO
The todo list for POCKET LISP

## V1
- [ ] keyword arguments
  `(def foo (a b :key c d e)
      (print $"{a}, {b}, {c}, {d}, {e}"))`

- [ ] lambda properties
  - `(lambda () :doc "hello" :macro true (+ 1 2 3 4))`
  
- [ ] `unwind-protect`
 - `(unwind-protect (error "foo")
        (print "hello")
        (print "world"))`
        
- [ ] error update
  - symbol / environment based
    - `*error-trace*`
    - `throw-type`
    - `throw-value`

- [ ] stacktrace reason
  
- [ ] move gc mode control into the environment
  - `(defvar *gc-mode* 'auto)`
  - `(defvar *gc-mode* 'manual)`
  - `(defvar *gc-mode* nil)` off
  
- [ ] Pretty Printing

- [ ] make sure we are when calling a function keeping the stack capacity +1 for the return value
  - initialize capacities for frames, and stack in init

- [ ] User Review of Macro

- [ ] Emacs Mode Syntax Highlighting
  - basic syntax highlighter

- [ ] Small, Big, Symbol, Pools
  
- [ ] Memory Used
  - `(memory-used) -> 10000`
  - keep track of dynamically allocated memory count
  - also keep track of current pool usage
  
- [ ] better wrap function

- [ ] Testing Suite

- [ ] Unicode Strings and Characters (utf8)
  - [ ] fn, λ, lambda
  
- [ ] integers should be pk_i32

- [ ] Document C Functions
- [ ] Documentation Properties
- [ ] README

- [ ] Full Code Review
  - Fug Bixes
  
- [ ] floats IEEE754
  - printing
  - parsing
  
- [ ] number parsing review
  
- [ ] remove printf

- [ ] Rust Build
   - review `mlua` rust package
   
# V1 Minor
- [ ] allocator object instead of malloc
- [ ] stream for printing

- [ ] implement `pk_set_props` pocket.h

- [ ] el-or
  - `(el-or '(1 2 3) 10) -> nil`
  
- [ ] function cloning

- [ ] keyword cache

- [ ] remove macro types and instead have a macro property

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
  
- [ ] Object on Function &<Object:Special-Form-Marker::(:doc "This is quote o algo.")>
- [ ] `and` and `or` function variants
  - `(apply 'and '(1 2 3 4 nil 5 6 7))`
  
- [ ] Variables
  - number printing style
    - decimal
    - octal
    - hexadecimal
  - gc enabled
  - pretty printing
  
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
