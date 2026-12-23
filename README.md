# RemoteShutdown
## Introduction
I'm working on a setup where I can remote start and shutdown my computers.
Starting computers remotely using WoL is easy and works.
But I could not find anything besides ssh to do the same thing for shutting down computers.
One could use something like

```bash
ssh -t user@remote-host 'sudo shutdown -h now'
```

but that would require a running ssh server.
Since ssh is very powerful and has a lot of functionality, it needs to be properly secure.
This means either password login (not recommended) or login via ssh key, which would not scale very well.
It also has a lot of functionality not needed for this project.

## Solution
So instead of using ssh, I intend to write a program similar to WoL but shutting down.
It listens to a specified port for a specific kind of package (similar to WoLs packages) and shuts down uppon receiving it.
