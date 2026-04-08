#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>
#include <openssl/provider.h>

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

int main(void) {
    char plaintext[1024];
    char key_in[1024];
    unsigned char key[8];
    unsigned char encrypted[2048];
    unsigned char decrypted[2048];
    int len = 0, outlen = 0, tmplen = 0;

    OSSL_PROVIDER_load(NULL, "default");
    OSSL_PROVIDER_load(NULL, "legacy");

    printf("Enter plaintext: ");
    read_line(plaintext, sizeof(plaintext));

    printf("Enter key phrase: ");
    read_line(key_in, sizeof(key_in));

    make_key(key_in, key, sizeof(key));

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        printf("Failed to create cipher context.\n");
        return 1;
    }

    if (EVP_EncryptInit_ex(ctx, EVP_des_ecb(), NULL, key, NULL) != 1) {
        printf("DES encrypt init failed.\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }

    if (EVP_EncryptUpdate(ctx, encrypted, &len, (unsigned char *)plaintext, (int)strlen(plaintext)) != 1) {
        printf("DES encrypt update failed.\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    outlen = len;

    if (EVP_EncryptFinal_ex(ctx, encrypted + outlen, &tmplen) != 1) {
        printf("DES encrypt final failed.\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    outlen += tmplen;
    EVP_CIPHER_CTX_free(ctx);

    printf("Encrypted text (hex): ");
    hex_print(encrypted, outlen);
    printf("\n");

    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        printf("Failed to create cipher context.\n");
        return 1;
    }

    if (EVP_DecryptInit_ex(ctx, EVP_des_ecb(), NULL, key, NULL) != 1) {
        printf("DES decrypt init failed.\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }

    if (EVP_DecryptUpdate(ctx, decrypted, &len, encrypted, outlen) != 1) {
        printf("DES decrypt update failed.\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    outlen = len;

    if (EVP_DecryptFinal_ex(ctx, decrypted + outlen, &tmplen) != 1) {
        printf("DES decrypt final failed.\n");
        EVP_CIPHER_CTX_free(ctx);
        return 1;
    }
    outlen += tmplen;
    EVP_CIPHER_CTX_free(ctx);

    decrypted[outlen] = '\0';
    printf("Decrypted text: %s\n", decrypted);
    return 0;
}

/*
Simple Algorithm:
1. Read plaintext and key phrase from the user.
2. Derive an 8-byte DES key by padding or truncating the user key.
3. Encrypt using DES in ECB mode with PKCS#7 padding.
4. Print the ciphertext in hexadecimal.
5. Decrypt with the same key.
6. Print the recovered plaintext.
*/


/*
--- Added for Assignment ---
How to Run (Ubuntu):
1. Compile:
   gcc -std=c11 des.c -o prog -lcrypto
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
