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

static char shift_char(char ch, int key) {
    if (isupper((unsigned char)ch)) {
        return (char)('A' + (ch - 'A' + key + 26) % 26);
    }
    if (islower((unsigned char)ch)) {
        return (char)('a' + (ch - 'a' + key + 26) % 26);
    }
    return ch;
}

int main(void) {
    char text[1024];
    char out[1024];
    int key;

    printf("Enter plaintext: ");
    read_line(text, sizeof(text));

    printf("Enter shift key: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid key.\n");
        return 1;
    }

    for (size_t i = 0; text[i] != '\0'; ++i) {
        out[i] = shift_char(text[i], key);
    }
    out[strlen(text)] = '\0';

    printf("Encrypted text: %s\n", out);

    for (size_t i = 0; out[i] != '\0'; ++i) {
        text[i] = shift_char(out[i], -key);
    }
    text[strlen(out)] = '\0';

    printf("Decrypted text: %s\n", text);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and shift key from the user.
2. For each letter, shift it forward by the key value.
3. Preserve case and leave non-letters unchanged.
4. Print the ciphertext.
5. Shift the ciphertext backward by the same key.
6. Print the recovered plaintext.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 caesar.c -o prog 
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
