#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "string_utils.h"

int main(int argc, char *argv[]) {
  char *endptr;
  char input[50];
  char bin[sizeof(long) * CHAR_BIT + 1] = "";
  long dec = 0;
  if (argc < 2) {
      fprintf(stderr, "Error: Expected usage: %s <value>.\n", argv[1]);
      return 1;
  }
   dec = strtol(argv[1], &endptr, 10);
  if (input == endptr) {
     fprintf(stderr, "Error: Inputed value could not be processed. \n");
    return 1;
  }
  if (errno == ERANGE) {
    fprintf(stderr, "Error: Inputed value too large for program. \n");
    return 1;
  }

  while (isspace((unsigned char)*endptr)) {
    endptr++;
  }
   if (*endptr != '\0') {
    fprintf(stderr, "Error: Found unexpected end character.\n.");
    return 1;
  }


  if (dec < 0) {
     fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
    return 1;
  }

  if (dec == 0) {
    printf("0 \n");
    return 0;
  }

  while (dec != 0) {
    if (dec % 2 == 0){
      strcat(bin, "0");
    }
    else {
      strcat(bin, "1");
    }
    dec = dec / 2;
  }
  char *rev; rev = strrev(bin);
  if (rev == NULL || rev[0] == '\0') {
    fprintf(stderr, "Error: String is either NULL or empty.");
    return 1;
  }

  printf("%s\n", rev);
  free(rev);
  return 0;
}
