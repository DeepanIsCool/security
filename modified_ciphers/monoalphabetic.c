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

static int validate_key(const char *key) {
    if (strlen(key) != 26) return 0;

    int seen[26] = {0};
    for (int i = 0; i < 26; ++i) {
        if (!isalpha((unsigned char)key[i])) return 0;
        int idx = toupper((unsigned char)key[i]) - 'A';
        if (seen[idx]) return 0;
        seen[idx] = 1;
    }
    return 1;
}

static char enc_char(char ch, const char *key) {
    if (isupper((unsigned char)ch)) return (char)toupper((unsigned char)key[ch - 'A']);
    if (islower((unsigned char)ch)) return (char)tolower((unsigned char)key[ch - 'a']);
    return ch;
}

static char dec_char(char ch, const char *key) {
    if (isupper((unsigned char)ch)) {
        ch = (char)toupper((unsigned char)ch);
        for (int i = 0; i < 26; ++i) {
            if (toupper((unsigned char)key[i]) == ch) return (char)('A' + i);
        }
    } else if (islower((unsigned char)ch)) {
        ch = (char)toupper((unsigned char)ch);
        for (int i = 0; i < 26; ++i) {
            if (toupper((unsigned char)key[i]) == ch) return (char)('a' + i);
        }
    }
    return ch;
}

int main(void) {
    char text[1024], key[128], enc[1024], dec[1024];

    printf("Enter plaintext: ");
    read_line(text, sizeof(text));

    printf("Enter 26-letter substitution key: ");
    read_line(key, sizeof(key));

    if (!validate_key(key)) {
        printf("Invalid key. Use 26 unique alphabetic letters.\n");
        return 1;
    }

    for (size_t i = 0; text[i] != '\0'; ++i) enc[i] = enc_char(text[i], key);
    enc[strlen(text)] = '\0';

    printf("Encrypted text: %s\n", enc);

    for (size_t i = 0; enc[i] != '\0'; ++i) dec[i] = dec_char(enc[i], key);
    dec[strlen(enc)] = '\0';

    printf("Decrypted text: %s\n", dec);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and a 26-letter substitution key from the user.
2. Check that the key contains 26 unique letters.
3. Replace each plaintext letter using the substitution alphabet.
4. Print the ciphertext.
5. Reverse the substitution using the same key.
6. Print the decrypted text.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 monoalphabetic.c -o prog 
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
