#include <err.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int fd;
  char *addr;
  off_t offset, pa_offset;
  size_t length;
  ssize_t s;
  struct stat sb;

  if (argc != 2) {
    exit(EXIT_FAILURE);
  }

  fd = open(argv[1], O_RDONLY);
  if (fd == -1)
    err(EXIT_FAILURE, "open");

  if (fstat(fd, &sb) == -1) /* To obtain file size */
    err(EXIT_FAILURE, "fstat");

  length = sb.st_size;

  addr = mmap(NULL, length, PROT_READ, MAP_PRIVATE, fd, 0);
  if (addr == MAP_FAILED)
    err(EXIT_FAILURE, "mmap");

  s = write(STDOUT_FILENO, addr, length);
  if (s != length) {
    if (s == -1)
      err(EXIT_FAILURE, "write");

    fprintf(stderr, "partial write");
    exit(EXIT_FAILURE);
  }

  munmap(addr, length);
  close(fd);

  exit(EXIT_SUCCESS);
}
