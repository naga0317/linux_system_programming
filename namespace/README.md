Understanding the Linux system calls
Let's connect the code to the Linux kernel.

API	What it does	Docker relevance
unshare()	    Creates new namespace context	Namespace isolation
clone()	        Creates a child process with namespace flags	Container process creation
fork()	        Creates a child process	Process creation
sethostname()	Changes namespace hostname	UTS isolation
mount()	        Mounts filesystem	Filesystem setup
execve()	    Executes application	Starts container application
waitpid()	    Waits for child	Process lifecycle

A key distinction:
- fork() creates a child process.
- unshare() changes the namespace context of the calling process for applicable namespaces.
- clone() can create a child directly with specified namespace flags.
- execve() replaces the current process image with another program.
