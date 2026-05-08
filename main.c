#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <limits.h>
#include <errno.h>
#include <sys/stat.h>

#define MAX_ARGS 64
#define DELIM " \t\r\n"

/* Function Prototypes */
void cmd_help(char **args);

void cmd_ls(char **args) {
  const char *path = args[1] ? args[1] : ".";
  DIR *dir = opendir(path);

  if (dir == NULL) {
    perror("ls");
    return;
  }

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    printf("%s  ", entry->d_name);
  }
  printf("\n");

  closedir(dir);
}

void cmd_cd(char **args) {
  if (args[1] == NULL) {
    fprintf(stderr, "cd: expected argument\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("cd");
    }
  }
}

void cmd_pwd(char **args) {
  (void)args;
  char cwd[PATH_MAX];
  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    printf("%s\n", cwd);
  } else {
    perror("pwd");
  }
}

void cmd_cp(char **args) {
  // Check for sufficient arguments
  if (args[1] == NULL || args[2] == NULL) {
    fprintf(stderr, "cp: usage: cp <source> <destination>\n");
    return;
  }

  // read with rb to avoid corruption
  FILE *src = fopen(args[1], "rb");
  if (src == NULL) {
    perror("cp: source");
    return;
  }

  // write with wb to avoid corruption
  FILE *dst = fopen(args[2], "wb");
  if (dst == NULL) {
    perror("cp: destination");
    fclose(src);
    return;
  }

  // determine the optimal buf_size
  struct stat st;
  fstat(fileno(src), &st);
  size_t buf_size = st.st_blksize;

  char buffer[buf_size];
  size_t bytes_read;

  while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
    if (fwrite(buffer, 1, bytes_read, dst) != bytes_read) {
      perror("cp: write error");
      fclose(src);
      fclose(dst);
      return;
    }
  }

  if (ferror(src)) {
    perror("cp: read error");
  }

  fclose(src);
  fclose(dst);
}


int recursive_rm(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) return -1;

    struct dirent *entry;
    int result = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Construct the full path of the entry
        char full_path[PATH_MAX];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        struct stat st;
        if (stat(full_path, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                if (recursive_rm(full_path) != 0) result = -1;
            } else {
                if (unlink(full_path) != 0) result = -1;
            }
        } else {
            result = -1;
        }
    }

    closedir(dir);

    if (rmdir(path) != 0) result = -1;

    return result;
}

void cmd_rm(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "rm: expected argument\n");
        return;
    }

    const char *path = args[1];
    struct stat st;

    if (stat(path, &st) != 0) {
        perror("rm: cannot access");
        return;
    }

    int status;
    if (S_ISDIR(st.st_mode)) {
        status = recursive_rm(path);
    } else {
        status = unlink(path);
    }

    if (status != 0) {
        perror("rm");
    }
}

void cmd_mv(char **args) {
  if (args[1] == NULL || args[2] == NULL) {
    fprintf(stderr, "mv: usage: mv <source> <destination>\n");
    return;
  }

  const char *src = args[1];
  const char *dst = args[2];
  char final_dst[PATH_MAX];
  struct stat st;

  if (stat(dst, &st) == 0 && S_ISDIR(st.st_mode)) {
    const char *basename = strrchr(src, '/');
    if (basename == NULL) {
      basename = src;
    } else {
      basename++; // Skip the '/'
    }

    snprintf(final_dst, sizeof(final_dst), "%s/%s", dst, basename);
    dst = final_dst;
  }

  if (rename(src, dst) != 0) {
    perror("mv");
  }
}

void cmd_exit(char **args) {
  (void)args;
  printf("Goodbye! Hope to see you again\n");
  exit(0);
}


/* Command structure */
typedef struct {
  char *name;
  void (*func)(char **args);
  char *description;
} command_t;

/* Supported commands */
command_t commands[] = {
    {"ls", cmd_ls, "List all files and directories in the current path"},
    {"cd", cmd_cd, "Navigate between directories"},
    {"pwd", cmd_pwd,
     "Print the absolute path of the current working directory"},
    {"cp", cmd_cp, "Copy files or directories"},
    {"rm", cmd_rm, "Remove files or recursively delete directories"},
    {"mv", cmd_mv, "Move or rename files and folders"},
    {"help", cmd_help, "Show this help message"},
    {"exit", cmd_exit, "Exit the file browser"},
    {NULL, NULL, NULL}};


void cmd_help(char **args) {
  (void)args;
  printf("C File Browser System - Available Commands:\n");
  for (int i = 0; commands[i].name != NULL; i++) {
    printf("  %-5s - %s\n", commands[i].name, commands[i].description);
  }
}

/* REPL Logic */
void execute(char **args) {
  if (args[0] == NULL)
    return;

  // loop over our command array
  for (int i = 0; commands[i].name != NULL; i++) {
    // use string compare to find the exact match
    if (strcmp(args[0], commands[i].name) == 0) {
      // if there exist a match, execute it
      commands[i].func(args);
      return;
    }
  }
  printf("Unknown command: %s. Type 'help' for available commands.\n", args[0]);
}

/* Split the line into many args*/
char **split_line(char *line) {
  int bufsize = MAX_ARGS;
  int position = 0;
  char **args = malloc(bufsize * sizeof(char *));
  char *argument;

  if (!args) {
    fprintf(stderr, "Allocation error\n");
    exit(EXIT_FAILURE);
  }

  // split the line based on delimiter
  argument = strtok(line, DELIM);
  while (argument != NULL) {
    args[position] = argument;
    position++;

    if (position >= bufsize) {
      // in real production we may permit more than 64 words, but for this app
      // we have no function that use more than 64 words, so we err here
        fprintf(stderr, "Allocation error\n");
        exit(EXIT_FAILURE);
    }

    argument = strtok(NULL, DELIM);
  }
  args[position] = NULL;
  return args;
}

/*read the line from stdin*/
char *read_line(void) {
  char *line = NULL;
  size_t bufsize = 0;

  int bytesRead = getline(&line, &bufsize, stdin);
  if (bytesRead == -1) {
    // if end of file, then exit success
    if (feof(stdin)) {
      exit(EXIT_SUCCESS);
    // if we can't read the line and it's not end of file, something went wrong
    } else {
      perror("read_line error");
      exit(EXIT_FAILURE);
    }
  }
  return line;
}

void repl_loop(void) {
  char *line;
  char **args;

  do {
    printf("> ");
    line = read_line();
    args = split_line(line);
    execute(args);

    free(line);
    free(args);
  } while (1);
}

int main(int argc, char **argv) {
  // cast to void to stop compiler warning
  (void)argc;
  (void)argv;
  
  printf("Type 'help' for commands, 'exit' to quit.\n\n");

  repl_loop();

  return EXIT_SUCCESS;
}
