#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "main.h"

#define MAX_FILE_SIZE 5000

/* Rule 9: add function header comment; Rule 8: consistent comment style */
static void // print usage line
usage(void) /* Rule 13: return type on its own line; name/params on next */
{
    printf("usage myencode <e|d> <uu|base64> <input filename>\n");
}

/* Rule 9/10: proper multi-line function comment with correct grammar */
/* Take the contents of a file and convert it to base64 or uuencoded format
 * and also convert from base64 or uuencoded format back to the original. */
int
main (int argc, char **argv)
{
    int i;
    struct stat sb;
    int mode;
    FILE *fp;
    char direction;
    const char *type; /* Rule 17: add const for read-only pointers */
    const char *filename; /* Rule 17: add const for read-only pointers */
    char *base64_encoded;
    char *base64_decoded;
    char buffer[MAX_FILE_SIZE];

    /* Rule 10: comment grammar; Rule 9 format */
    if (argc != 4) {
       usage();
       exit(1); /* Rule 20: exit non-zero on error */
    }

    direction = argv[1][0];
    type = argv[2];
    filename = argv[3];
  
    if ((fp = fopen(filename, "r")) == NULL) {
        perror("Error");
        exit(1);
    }

    if (strcmp(type, "uu") == 0) {
        fstat (fileno (fp), &sb);
        mode = sb.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO);

        switch (direction) {
        case 'e':
            printf ("begin %o %s\n", mode, filename);
            encode (fp);
            printf ("end\n");
            break;
        case 'd':
            decode (filename, fp);
            break;
        default:
            usage();
            exit(1);
        }
    } else if (strcmp(type, "base64") == 0) {
        for (i = 0; i < MAX_FILE_SIZE; i++)
        {
            int c = getc(fp);

            if (c == EOF)
            {
                buffer[i] = '\0'; /* Rule 3: use '\0' for null char */
                break;
            }

            buffer[i] = c;
        }
        switch (direction) {
        case 'e':
            base64_encoded = base64_encode(buffer, strlen(buffer));
            printf("%s\n", base64_encoded);
            break;
        case 'd':
            base64_decoded = base64_decode(buffer);
            printf("%s\n", base64_decoded);
            break;
        default:
            usage(); /* Rule 15: provide default in switch */
            exit(1);
        }
    } else {
        usage(); /* Rule 14: conditional braces and spacing */
        exit(1);
    }

    exit (0); /* Rule 20: success is 0 */
}
