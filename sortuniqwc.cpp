#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(int argc, char *arv[])
{
    pid_t pid;
    int fd1[2], fd2[2];

    // create first pipe fd1
    if (pipe(fd1) == -1)
    {
        // pipe error
        fprintf(stderr, "pipe fd1\n");
        return 1;
    }

    //  fork first child
    pid = fork(); // create first child for sort
    if (pid < 0)
    { // fork error
        fprintf(stderr, "sort fork\n");
        return 1;
    }

    // first child process, run sort
    if (pid == 0)
    { 
        // tie write end of pipe fd1 to standard output (file descriptor 1)
        dup2(fd1[1], 1);
        // close read end of pipe fd1
        close(fd1[0]);
        // start the sort command using execlp
        execlp("/usr/bin/sort", "sort", NULL);
        // should not get here
        fprintf(stderr, "sort error\n");
        return 1;
    }

    // create second pipe fd2
     if (pipe(fd2) == -1)
    {
        // pipe error
        fprintf(stderr, "pipe fd2\n");
        return 1;
    }

    //  fork second child
    pid = fork(); // create second child for uniq
    if (pid < 0)
    { // fork error
        fprintf(stderr, "uniq fork\n");
        return 1;
    }
    // second child process, run uniq
    if (pid == 0)
    { 
        // tie read end of fd1 to standard input (file descriptor 0)
        dup2(fd1[0], 0);
        // tie write end of fd2 to standard output (file descriptor 1)
        dup2(fd2[1], 1);
        // close write end of pipe fd1
        close(fd1[1]);
        // close read end of pipe fd2
        close(fd2[0]);
        // start the uniq command using execlp
        execlp("/usr/bin/uniq", "uniq", NULL);
        // should not get here
        fprintf(stderr, "uniq error\n");
        return 1;
    }

    // fork third child
    pid = fork(); // create third child for wc -l
    if (pid < 0)
    {
        // fork error
        fprintf(stderr, "wc -l fork\n");
        return 1;
    }
    // third child process, run wc -l
    if (pid == 0)
    { 
        // tie read end of fd2 to standard input (file descriptor 0)
        dup2(fd2[0], 0);
        // close write end of pipe fd2
        close(fd2[1]);
        // close read end of pipe fd1
        close(fd1[0]);
        // close write end of pipe fd1
        close(fd1[1]);
        // start the wc -l command using execlp
        execlp("/usr/bin/wc", "wc", "-l", NULL);
        // should not get here
        fprintf(stderr, "wc -l error\n");
        return 1;
    }
    // parent process code
    // close both ends of pipes fd1 and fd2
    close(fd1[0]);
    close(fd1[1]);
    close(fd2[0]);
    close(fd2[1]);

    // wait for third process to end.
    waitpid(pid, NULL, 0);
    return 0;
}