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

static void build_matrix(const char *key, char mat[5][5]) {
    int used[26] = {0};
    used['J' - 'A'] = 1;

    char temp[256];
    size_t k = 0;

    for (size_t i = 0; key[i] != '\0'; ++i) {
        if (isalpha((unsigned char)key[i])) {
            char ch = (char)toupper((unsigned char)key[i]);
            if (ch == 'J') ch = 'I';
            if (!used[ch - 'A']) {
                used[ch - 'A'] = 1;
                temp[k++] = ch;
            }
        }
    }

    for (char ch = 'A'; ch <= 'Z'; ++ch) {
        if (ch == 'J') continue;
        if (!used[ch - 'A']) {
            used[ch - 'A'] = 1;
            temp[k++] = ch;
        }
    }
    temp[k] = '\0';

    k = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            mat[i][j] = temp[k++];
        }
    }
}

static void find_pos(char mat[5][5], char ch, int *r, int *c) {
    if (ch == 'J') ch = 'I';
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (mat[i][j] == ch) {
                *r = i;
                *c = j;
                return;
            }
        }
    }
}

static void prepare_text(const char *in, char *out) {
    char tmp[1024];
    size_t k = 0;

    for (size_t i = 0; in[i] != '\0'; ++i) {
        if (isalpha((unsigned char)in[i])) {
            char ch = (char)toupper((unsigned char)in[i]);
            if (ch == 'J') ch = 'I';
            tmp[k++] = ch;
        }
    }
    tmp[k] = '\0';

    size_t j = 0;
    for (size_t i = 0; tmp[i] != '\0'; ) {
        char a = tmp[i];
        char b = tmp[i + 1];
        out[j++] = a;
        if (b == '\0') {
            out[j++] = 'X';
            i++;
        } else if (a == b) {
            out[j++] = 'X';
            i++;
        } else {
            out[j++] = b;
            i += 2;
        }
    }
    if (j % 2 != 0) out[j++] = 'X';
    out[j] = '\0';
}

static void encrypt_pair(char mat[5][5], char a, char b, char *o1, char *o2) {
    int r1, c1, r2, c2;
    find_pos(mat, a, &r1, &c1);
    find_pos(mat, b, &r2, &c2);

    if (r1 == r2) {
        *o1 = mat[r1][(c1 + 1) % 5];
        *o2 = mat[r2][(c2 + 1) % 5];
    } else if (c1 == c2) {
        *o1 = mat[(r1 + 1) % 5][c1];
        *o2 = mat[(r2 + 1) % 5][c2];
    } else {
        *o1 = mat[r1][c2];
        *o2 = mat[r2][c1];
    }
}

static void decrypt_pair(char mat[5][5], char a, char b, char *o1, char *o2) {
    int r1, c1, r2, c2;
    find_pos(mat, a, &r1, &c1);
    find_pos(mat, b, &r2, &c2);

    if (r1 == r2) {
        *o1 = mat[r1][(c1 + 4) % 5];
        *o2 = mat[r2][(c2 + 4) % 5];
    } else if (c1 == c2) {
        *o1 = mat[(r1 + 4) % 5][c1];
        *o2 = mat[(r2 + 4) % 5][c2];
    } else {
        *o1 = mat[r1][c2];
        *o2 = mat[r2][c1];
    }
}

int main(void) {
    char key[512], text[1024], prepared[1024], cipher[1024], recovered[1024];
    char mat[5][5];

    printf("Enter Playfair key: ");
    read_line(key, sizeof(key));

    printf("Enter plaintext: ");
    read_line(text, sizeof(text));

    build_matrix(key, mat);
    prepare_text(text, prepared);

    size_t len = strlen(prepared);
    for (size_t i = 0; i < len; i += 2) {
        encrypt_pair(mat, prepared[i], prepared[i + 1], &cipher[i], &cipher[i + 1]);
    }
    cipher[len] = '\0';

    printf("Encrypted text: %s\n", cipher);

    len = strlen(cipher);
    for (size_t i = 0; i < len; i += 2) {
        decrypt_pair(mat, cipher[i], cipher[i + 1], &recovered[i], &recovered[i + 1]);
    }
    recovered[len] = '\0';

    printf("Decrypted text: %s\n", recovered);
    return 0;
}

/*
Simple Algorithm:
1. Read the Playfair key and plaintext from the user.
2. Build the 5x5 key matrix, merging J with I.
3. Split the plaintext into digraphs and insert X where required.
4. Encrypt each digraph using Playfair rules.
5. Print the ciphertext.
6. Apply the reverse Playfair rules to decrypt and print the result.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 playfair.c -o prog 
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
