(require 'dap-mode)
(require 'project)


(dap-register-debug-template
 "Meaning Debug"
 (let* ((root (project-root (project-current)))
        (bin-dir (expand-file-name "bin" root)))
   (list :type "cppdbg"
         :request "launch"
         :name "Meaning"
         :MIMode "gdb"
         :miDebuggerPath "/usr/bin/gdb"
         :program (expand-file-name "meaning_debug" bin-dir)
         :cwd bin-dir
         :arguments "park park")))

(provide 'dap-templates)
