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
    for (unsigned long i = 0 ; i < strlen(bin); i++) {
        if (rev[i] == '1') {
        value += pow(2, i);
        }
    }
    printf("%ld \n", value);
    free(rev);
}

void help_text() {
    char *intended_use = "usage: tobi_c [-r] value";
    printf("%s \n", intended_use);

    //usage: at [-q x] [-f file] [-m] time
    //       at -c job [job ...]
    //       at [-f file] -t [[CC]YY]MMDDhhmm[.SS]
    //       at -r job [job ...]
    //       at -l -q queuename
    //       at -l [job ...]
    //       atq [-q x] [-v]
    //       atrm job [job ...]
    //       batch [-f file] [-m]
}

int main(int argc, char *argv[]) {
  char *endptr;
  char input[50];
  //char bin[sizeof(long) * CHAR_BIT + 1] = "";
  long dec = 0;
  if (argc == 1) {
      help_text();
      return 0;
  }

if (strcmp(argv[1],"-r") == 0) {
    if (argv[2] == NULL) {
        fprintf(stderr, "Error: Missing binary value to convert. \n");
        return 1;
    }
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


  return 0;
}
