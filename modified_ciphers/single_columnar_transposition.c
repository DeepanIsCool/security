#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static char *encrypt_columnar(const char *text, int cols) {
    size_t len = strlen(text);
    int rows = (int)((len + cols - 1) / cols);
    char *mat = (char *)malloc((size_t)rows * cols);
    char *out = (char *)malloc(len + (size_t)(rows * cols - len) + 1);
    if (!mat || !out) return NULL;

    size_t k = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            mat[r * cols + c] = (k < len) ? text[k++] : 'X';
        }
    }

    k = 0;
    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r < rows; ++r) {
            out[k++] = mat[r * cols + c];
        }
    }
    out[k] = '\0';

    free(mat);
    return out;
}

static char *decrypt_columnar(const char *cipher, int cols) {
    size_t len = strlen(cipher);
    int rows = (int)((len + cols - 1) / cols);
    char *mat = (char *)malloc((size_t)rows * cols);
    char *out = (char *)malloc(len + 1);
    if (!mat || !out) return NULL;

    size_t k = 0;
    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r < rows; ++r) {
            mat[r * cols + c] = (k < len) ? cipher[k++] : 'X';
        }
    }

    k = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            out[k++] = mat[r * cols + c];
        }
    }
    out[k] = '\0';

    free(mat);
    return out;
}

int main(void) {
    char text[1024];
    int cols;

    printf("Enter plaintext: ");
    read_line(text, sizeof(text));

    printf("Enter number of columns: ");
    if (scanf("%d", &cols) != 1 || cols <= 1) {
        printf("Columns must be greater than 1.\n");
        return 1;
    }

    char *cipher = encrypt_columnar(text, cols);
    if (!cipher) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Encrypted text: %s\n", cipher);

    char *plain = decrypt_columnar(cipher, cols);
    if (!plain) {
        free(cipher);
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Decrypted text: %s\n", plain);

    free(cipher);
    free(plain);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and the number of columns.
2. Write the text row-wise into a matrix and pad empty cells with X.
3. Read the matrix column-wise to form the ciphertext.
4. Print the ciphertext.
5. To decrypt, rebuild the matrix column-wise.
6. Read row-wise to recover the original text.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 single_columnar_transposition.c -o prog 
2. Run:
   ./prog

Sample Input:
Enter required inputs when prompted
Example:
HELLO
3
Output:
KHOOR
*/
