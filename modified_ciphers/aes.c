#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <openssl/evp.h>
#include <openssl/err.h>

static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static void make_key(const char *input, unsigned char *key, size_t key_len) {
    memset(key, 0, key_len);
    size_t n = strlen(input);
    if (n > key_len) n = key_len;
    memcpy(key, input, n);
}

static void hex_print(const unsigned char *data, int len) {
    for (int i = 0; i < len; ++i) {
        printf("%02X", data[i]);
    }
}

static int aes_encrypt_decrypt(const char *plaintext, const char *key_in) {
    unsigned char key[32];
    unsigned char outbuf[2048];
    unsigned char plainbuf[2048];
    int len, outlen, tmplen;

    make_key(key_in, key, sizeof(key));
    size_t plain_len = strlen(plaintext);
    if (plain_len >= sizeof(plainbuf)) {
        printf("Input too long.\n");
        return 1;
    }
    memcpy(plainbuf, plaintext, plain_len);

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return 1;

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_ecb(), NULL, key, NULL) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }

    if (EVP_EncryptUpdate(ctx, outbuf, &len, plainbuf, (int)plain_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    outlen = len;

    if (EVP_EncryptFinal_ex(ctx, outbuf + outlen, &tmplen) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    outlen += tmplen;
    EVP_CIPHER_CTX_free(ctx);

    printf("Encrypted text (hex): ");
    hex_print(outbuf, outlen);
    printf("\n");

    unsigned char decrypted[2048];
    int declen = 0;

    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) return 1;

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_ecb(), NULL, key, NULL) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }

    if (EVP_DecryptUpdate(ctx, decrypted, &len, outbuf, outlen) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    declen = len;

    if (EVP_DecryptFinal_ex(ctx, decrypted + declen, &tmplen) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    declen += tmplen;
    EVP_CIPHER_CTX_free(ctx);

    decrypted[declen] = '\0';
    printf("Decrypted text: %s\n", decrypted);
    return 0;
}

int main(void) {
    char plaintext[1024];
    char key[1024];

    printf("Enter plaintext: ");
    read_line(plaintext, sizeof(plaintext));

    printf("Enter key phrase: ");
    read_line(key, sizeof(key));

    if (aes_encrypt_decrypt(plaintext, key) != 0) {
        printf("AES operation failed.\n");
        return 1;
    }
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and key phrase from the user.
2. Derive a 256-bit key by padding or truncating the user key.
3. Encrypt using AES-256 in ECB mode with PKCS#7 padding.
4. Print the ciphertext in hexadecimal.
5. Decrypt the ciphertext with the same key.
6. Print the recovered plaintext.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 aes.c -o prog -lcrypto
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
