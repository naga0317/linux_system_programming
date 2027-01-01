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

How to debug namespaces using /proc
Linux exposes namespace information through /proc.
Check the host namespaces
ls -l /proc/1/ns/

Check your process namespaces
ls -l /proc/self/ns/

Example:
cgroup -> cgroup:[4026531835]
ipc    -> ipc:[4026531839]
mnt    -> mnt:[4026531841]
net    -> net:[4026531840]
pid    -> pid:[4026531836]
uts    -> uts:[4026531838]
user   -> user:[4026531837]

These identifiers are illustrative.

Processes with the same namespace inode identifier share that namespace.

You can also use:
readlink /proc/self/ns/pid
readlink /proc/self/ns/net
readlink /proc/self/ns/mnt
readlink /proc/self/ns/uts

Network namespace isolation
Next, let's understand how Docker gives containers independent network stacks.

Create a network namespace using:
sudo unshare --net /bin/bash


Inside the new shell:
ip link show


You will typically see only the loopback interface:
1: lo: <LOOPBACK> mtu 65536 ...


Bring it up:
ip link set lo up


Check interfaces:
ip addr


Exit:
exit


Your original host networking remains unchanged.

This demonstrates how a container can have its own network stack.
10. Common errors and troubleshooting
Error	Possible reason
unshare: Operation not permitted	Missing namespace creation privileges
sethostname: Operation not permitted	Missing CAP_SYS_ADMIN in the relevant user namespace
mount: permission denied	Insufficient mount privileges
fork: Resource temporarily unavailable	Process or system resource limit
ps shows unexpected processes	/proc not mounted correctly in the new PID namespace
For the initial experiments, use:
sudo ./basic_container

