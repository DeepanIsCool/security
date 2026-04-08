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

static int key_index(char ch) {
    return toupper((unsigned char)ch) - 'A';
}

int main(void) {
    char text[1024], key[1024], enc[1024], dec[1024];
    size_t klen, j = 0;

    printf("Enter plaintext: ");
    read_line(text, sizeof(text));

    printf("Enter key: ");
    read_line(key, sizeof(key));

    klen = strlen(key);
    if (klen == 0) {
        printf("Key cannot be empty.\n");
        return 1;
    }

    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (isalpha((unsigned char)text[i])) {
            int shift = key_index(key[j % klen]);
            if (isupper((unsigned char)text[i])) {
                enc[i] = (char)('A' + (text[i] - 'A' + shift) % 26);
            } else {
                enc[i] = (char)('a' + (text[i] - 'a' + shift) % 26);
            }
            j++;
        } else {
            enc[i] = text[i];
        }
    }
    enc[strlen(text)] = '\0';

    printf("Encrypted text: %s\n", enc);

    j = 0;
    for (size_t i = 0; enc[i] != '\0'; ++i) {
        if (isalpha((unsigned char)enc[i])) {
            int shift = key_index(key[j % klen]);
            if (isupper((unsigned char)enc[i])) {
                dec[i] = (char)('A' + (enc[i] - 'A' - shift + 26) % 26);
            } else {
                dec[i] = (char)('a' + (enc[i] - 'a' - shift + 26) % 26);
            }
            j++;
        } else {
            dec[i] = enc[i];
        }
    }
    dec[strlen(enc)] = '\0';

    printf("Decrypted text: %s\n", dec);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and keyword.
2. Repeat the keyword across the plaintext.
3. Shift each alphabetic character using the matching key letter.
4. Print the ciphertext.
5. Subtract the same key shifts for decryption.
6. Print the recovered plaintext.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 vigenere.c -o prog 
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
