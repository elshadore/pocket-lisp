#ifndef REPL_H
#define REPL_H

#define REPL_CODE \
 "(defvar repl-running true)\n" \
 "\n" \
 "(defun test-1 ()\n" \
 "  (pp '(defun cube (x) (* x x x))))\n" \
 "\n" \
 "(defun test-2 ()\n" \
 "  (prettify-file-save \"./src/lisp/std.pk\" \"./example/pretty.pk\"))\n" \
 "\n" \
 "(defun repl-quit ()\n" \
 "  :doc \"Quits the repl.\"\n" \
 "  (setq repl-running nil))\n" \
 "\n" \
 "(defun parse-eval-print (string)\n" \
 "  :doc \"In pseudo code runs (print (evlist (parse-exprlist))).\"\n" \
 "  (print (catch 'error\n" \
 "      (var forms (parse-exprlist string))\n" \
 "      (var result nil)\n" \
 "      (while (not (nil? forms))\n" \
 "         (setq result (eval (car forms)))\n" \
 "         (setq forms (cdr forms)))\n" \
 "      result)))\n" \
 "\n" \
 "(when (= (cadr args) \"-e\")\n" \
 "  (setq repl-running nil)\n" \
 "  (parse-eval-print (caddr args)))\n" \
 "\n" \
 "(while repl-running\n" \
 "  (puts \"LISP>> \")\n" \
 "  (var input (read-user-input))\n" \
 "  (if input\n" \
 "      (parse-eval-print input)\n" \
 "    (repl-quit)))\n" \
 "\n" \
 "'quit\n"

#endif // REPL_H
