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
    char *out = (char *)malloc((size_t)rows * cols + 1);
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
    char *out = (char *)malloc((size_t)rows * cols + 1);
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

static void rstrip_x(char *s) {
    size_t len = strlen(s);
    while (len > 0 && s[len - 1] == 'X') {
        s[--len] = '\0';
    }
}

int main(void) {
    char text[2048];
    int key1, key2;

    printf("Enter plaintext: ");
    read_line(text, sizeof(text));

    printf("Enter first column key: ");
    if (scanf("%d", &key1) != 1 || key1 <= 1) {
        printf("Invalid key.\n");
        return 1;
    }

    printf("Enter second column key: ");
    if (scanf("%d", &key2) != 1 || key2 <= 1) {
        printf("Invalid key.\n");
        return 1;
    }

    char *step1 = encrypt_columnar(text, key1);
    if (!step1) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    char *cipher = encrypt_columnar(step1, key2);
    if (!cipher) {
        free(step1);
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Encrypted text: %s\n", cipher);

    char *step2 = decrypt_columnar(cipher, key2);
    char *plain = decrypt_columnar(step2, key1);

    if (!step2 || !plain) {
        free(step1);
        free(cipher);
        free(step2);
        printf("Memory allocation failed.\n");
        return 1;
    }

    rstrip_x(plain);
    printf("Decrypted text: %s\n", plain);

    free(step1);
    free(cipher);
    free(step2);
    free(plain);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and two column counts from the user.
2. Apply a columnar transposition with the first key.
3. Apply a second columnar transposition on the result.
4. Print the final ciphertext.
5. Reverse the process using the second key first, then the first key.
6. Print the recovered plaintext.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 double_columnar_transposition.c -o prog 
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
