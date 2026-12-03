#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include "string_utils.h"

int decimal_to_bi(long value) {
    char bin[64]="";
   if (value < 0) {
      fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
     return 1;
   }

   if (value == 0) {
     printf("0 \n");
     return 0;
   }

   while (value != 0) {
     if (value % 2 == 0){
       strcat(bin, "0");
     }
     else {
       strcat(bin, "1");
     }
     value = value / 2;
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

void bin_to_decimal(char bin[]) {
    char *rev; rev = strrev(bin);
    long value = 0;
    for (int i = 0 ; i < strlen(bin); i++) {
        if (rev[i] == '1') {
        value += pow(2, i);
        }
    }
    printf("%ld \n", value);
    free(rev);
}

int main(int argc, char *argv[]) {
  char *endptr;
  char input[50];
  char bin[sizeof(long) * CHAR_BIT + 1] = "";
  long dec = 0;
  if (argc < 2) {
      fprintf(stderr, "Error: Expected usage: %s <value>.\n", argv[1]);
      return 1;
  } else {
      if (strcmp(argv[1],"-r") == 0) {
        bin_to_decimal(argv[2]);
      } else {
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
          return decimal_to_bi(dec);
      }
  }


  return 0;
}
