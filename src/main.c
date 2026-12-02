#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "string_utils.h"

int main() {
  int dec;
  char bin[INT_MAX] = "";
  scanf("%d", &dec);
  if (dec < 0) {
    printf("Could not convert negative integer to binary \n");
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
