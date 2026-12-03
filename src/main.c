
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

int bin_to_decimal(char bin[]) {
    char *rev; rev = strrev(bin);
    long value = 0;
    for (unsigned long i = 0 ; i < strlen(bin); i++) {
        if (rev[i] == '1') {
        value += pow(2, i);
        }
    }
    printf("%ld \n", value);
    free(rev);
    return 0;
}

int decimal_to_hex(long value) {
    char hex[64]="";
   if (value < 0) {
      fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
     return 1;
   }

   if (value == 0) {
     printf("0 \n");
     return 0;
   }

   while (value != 0) {
       int res =  value % 16;
       if  (res > 9) {
           switch (res) {
               case 10:
                   strcat(hex, "a");
                   break;
               case 11:
                   strcat(hex, "b");
                   break;
               case 12:
                   strcat(hex, "c");
                   break;
               case 13:
                   strcat(hex,  "d");
                   break;
               case 14:
                   strcat(hex, "e");
                   break;
               case 15:
                   strcat(hex, "f");
                   break;
           }

           } else {
               char str[2];
               snprintf(str, sizeof(str), "%d", res);
               strcat(hex, str);
           }
       value = value / 16;
       }
   char *rev; rev = strrev(hex);
   if (rev == NULL || rev[0] == '\0') {
     fprintf(stderr, "Error: String is either NULL or empty.");
     return 1;
   }

   printf("%s\n", rev);
   free(rev);
   return 0;

}

int hex_to_decimal(char hex[]) {
    char *rev; rev = strrev(hex);
    long value = 0;
    for (unsigned long i = 0 ; i < strlen(hex); i++) {
        if (rev[i] == 'a') value += pow(16, i) * 10;
        else if (rev[i] == 'b') value += pow(16, i) * 11;
        else if (rev[i] == 'c') value += pow(16, i) * 12;
        else if (rev[i] == 'd') value += pow(16, i) * 13;
        else if (rev[i] == 'e') value += pow(16, i) * 14;
        else if (rev[i] == 'f') value += pow(16, i) * 15;
        else { value += pow(16, i) * (rev[i] - '0'); }
    }
    printf("%ld \n", value);
    free(rev);
    return 0;
}

int decimal_to_oct(long value) {
    char oct[64]="";
   if (value < 0) {
      fprintf(stderr, "Error: Could not convert negative integer to binary \n.");
     return 1;
   }

   if (value == 0) {
     printf("0 \n");
     return 0;
   }

   while (value != 0) {
       int res =  value % 8;

               char str[2];
               snprintf(str, sizeof(str), "%d", res);
               strcat(oct, str);

       value = value / 8;
       }
   char *rev; rev = strrev(oct);
   if (rev == NULL || rev[0] == '\0') {
     fprintf(stderr, "Error: String is either NULL or empty.");
     return 1;
   }

   printf("%s\n", rev);
   free(rev);
   return 0;

}

int oct_to_decimal(char oct[]) {
    char *rev; rev = strrev(oct);
    long value = 0;
    for (unsigned long i = 0 ; i < strlen(oct); i++) {
     value += pow(8, i) * (rev[i] - '0');
    }
    printf("%ld \n", value);
    free(rev);
    return 0;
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
    if (strcmp(argv[2], "-hx") == 0) {
        if (argv[3] == NULL) {
            fprintf(stderr, "Error: Missing hexadecimal value to convert. \n");
            return 1;
        }
        return hex_to_decimal(argv[3]);
    }
    if (strcmp(argv[2], "-ot") == 0) {
        if (argv[3] == NULL) {
            fprintf(stderr, "Error: Missing hexadecimal value to convert. \n");
            return 1;
        }
        return oct_to_decimal(argv[3]);
    }
    if (argv[3] == NULL) {
        fprintf(stderr, "Error: Missing binary value to convert. \n");
        return 1;
    }
    bin_to_decimal(argv[3]);
    } else if (strcmp(argv[1],"-hx") == 0) {
        if (argv[2] == NULL) {
            fprintf(stderr, "Error: Missing binary value to convert. \n");
            return 1;
        }
        dec = strtol(argv[2], &endptr, 10);
        decimal_to_hex(dec);
    } else if (strcmp(argv[1],"-ot") == 0) {
        if (argv[2] == NULL) {
            fprintf(stderr, "Error: Missing binary value to convert. \n");
            return 1;
        }
        dec = strtol(argv[2], &endptr, 10);
        decimal_to_oct(dec);
    }  else {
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
