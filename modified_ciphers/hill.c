#include <stdio.h>
#include <string.h>
#include <ctype.h>

static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static int mod26(int x) {
    x %= 26;
    if (x < 0) x += 26;
    return x;
}

static int egcd(int a, int b, int *x, int *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    int x1, y1;
    int g = egcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

static int mod_inverse(int a, int m) {
    int x, y;
    int g = egcd(mod26(a), m, &x, &y);
    if (g != 1) return -1;
    return mod26(x);
}

static void clean_text(const char *in, char *out) {
    size_t j = 0;
    for (size_t i = 0; in[i] != '\0'; ++i) {
        if (isalpha((unsigned char)in[i])) {
            out[j++] = (char)toupper((unsigned char)in[i]);
        }
    }
    if (j % 2 != 0) out[j++] = 'X';
    out[j] = '\0';
}

static void encrypt_pair(int a, int b, int k[2][2], int *c1, int *c2) {
    *c1 = mod26(k[0][0] * a + k[0][1] * b);
    *c2 = mod26(k[1][0] * a + k[1][1] * b);
}

static void decrypt_pair(int a, int b, int inv[2][2], int *p1, int *p2) {
    *p1 = mod26(inv[0][0] * a + inv[0][1] * b);
    *p2 = mod26(inv[1][0] * a + inv[1][1] * b);
}

int main(void) {
    char plaintext[1024], cleaned[1024], cipher[1024], recovered[1024];
    int key[2][2];

    printf("Enter plaintext: ");
    read_line(plaintext, sizeof(plaintext));

    printf("Enter 2x2 key matrix values (a b c d for [[a,b],[c,d]]): ");
    if (scanf("%d %d %d %d", &key[0][0], &key[0][1], &key[1][0], &key[1][1]) != 4) {
        printf("Invalid matrix input.\n");
        return 1;
    }

    clean_text(plaintext, cleaned);
    size_t len = strlen(cleaned);
    if (len == 0) {
        printf("Plaintext must contain letters.\n");
        return 1;
    }

    int det = mod26(key[0][0] * key[1][1] - key[0][1] * key[1][0]);
    int det_inv = mod_inverse(det, 26);
    if (det_inv == -1) {
        printf("Key matrix is not invertible modulo 26.\n");
        return 1;
    }

    int inv[2][2];
    inv[0][0] = mod26(det_inv * key[1][1]);
    inv[0][1] = mod26(det_inv * -key[0][1]);
    inv[1][0] = mod26(det_inv * -key[1][0]);
    inv[1][1] = mod26(det_inv * key[0][0]);

    for (size_t i = 0; i < len; i += 2) {
        int a = cleaned[i] - 'A';
        int b = cleaned[i + 1] - 'A';
        int c1, c2;
        encrypt_pair(a, b, key, &c1, &c2);
        cipher[i] = (char)('A' + c1);
        cipher[i + 1] = (char)('A' + c2);
    }
    cipher[len] = '\0';

    printf("Encrypted text: %s\n", cipher);

    for (size_t i = 0; i < len; i += 2) {
        int a = cipher[i] - 'A';
        int b = cipher[i + 1] - 'A';
        int p1, p2;
        decrypt_pair(a, b, inv, &p1, &p2);
        recovered[i] = (char)('A' + p1);
        recovered[i + 1] = (char)('A' + p2);
    }
    recovered[len] = '\0';

    printf("Decrypted text: %s\n", recovered);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and a 2x2 key matrix from the user.
2. Keep only alphabetic characters, convert them to uppercase, and pad with X if needed.
3. Encrypt each pair of letters using matrix multiplication modulo 26.
4. Print the ciphertext.
5. Compute the inverse matrix modulo 26.
6. Use it to decrypt the ciphertext and print the result.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 hill.c -o prog 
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
