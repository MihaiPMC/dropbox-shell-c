# Dropbox Shell in C

A Unix shell for Dropbox built as an Operating Systems coursework project. It launches `dbxcli` in a child process with `fork` and waits for it to finish.

## Build and try it locally

Compile the program and send it `exit` to check that it starts and returns to your terminal. This uses no Dropbox account or network connection.

```sh
cc -std=c17 -Wall -Wextra -o shell_dropbox shell_dropbox.c
printf 'exit\n' | ./shell_dropbox
```

The shell prints the prompt and exits with `Iesire din program...`.

## Connect to Dropbox

Install [dbxcli](https://github.com/dropbox/dbxcli) for your operating system and place it on your `PATH`. The shell also accepts an executable named `dbxcli` in its working directory. Authenticate with `dbxcli account`, start `./shell_dropbox`, and enter `ls /` for a read-only listing of the Dropbox root. Enter `exit` to leave the shell.

The shell supports `ls`, `mkdir`, `rm`, `mv`, `du`, `account`, `cp`, and `exit`. With `cp`, a source beginning with `/` is treated as a Dropbox path. A relative source that exists locally is uploaded, and other relative sources are treated as Dropbox paths.

The assignment is in [docs/](docs/) and sample text files are in [examples/](examples/).
