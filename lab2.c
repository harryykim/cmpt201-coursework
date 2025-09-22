#define _POSIX_C_SOURCE 200809

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wait.h>

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  char *line = NULL;
  size_t n;

  for (;;) {
    printf("Please enter a command:\n");
    ssize_t len = getline(&line, &n, stdin);
    if (len == -1) {
      perror("Failed to read line!\n");
      break;
    } else if (len > 0 && line[len - 1] != '\0') {
      line[len - 1] = '\0';
    }

    printf("Got: %s\n", line);

    pid_t pid = fork();

    if (pid) {
      int status = 0;
      if (waitpid(pid, &status, 0) == 1) {
        perror("waitpid failed!\n");
        return EXIT_FAILURE;
      }
      if (WIFEXITED(status)) {
        printf("child exited.\n");
      } else {
        printf("Not WIFEXITED?\n");
      }
    } else {
      if (execl(line, line, (char *)NULL)) {
        perror("execl failed!\n");
        exit(EXIT_FAILURE);
      }
      exit(0);
    }
  }

  return 0;
}
