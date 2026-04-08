#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/rsa.h>
#include <openssl/rand.h>
#include <openssl/err.h>

// Helper function to handle OpenSSL errors
void handleErrors(void) {
    ERR_print_errors_fp(stderr);
    abort();
}

int main() {
    printf("--- SENDER SIDE (ALICE) ---\n");

    // ---------------------------------------------------------
    // 1. Create the plaintext file (msg.txt)
    // ---------------------------------------------------------
    const char *original_message = "Hello Bob. This is a highly confidential message. Do not share.";
    FILE *f_msg = fopen("msg.txt", "wb");
    if (!f_msg) { perror("Failed to create msg.txt"); exit(1); }
    fwrite(original_message, 1, strlen(original_message), f_msg);
    fclose(f_msg);
    printf("[+] Created msg.txt\n");

    // ---------------------------------------------------------
    // 2. Generate RSA 2048-bit key pair for Bob
    // ---------------------------------------------------------
    printf("[+] Generating RSA 2048-bit key pair for Bob...\n");
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, NULL);
    if (!ctx) handleErrors();
    if (EVP_PKEY_keygen_init(ctx) <= 0) handleErrors();
    if (EVP_PKEY_CTX_set_rsa_keygen_bits(ctx, 2048) <= 0) handleErrors();
    
    EVP_PKEY *bob_keypair = NULL;
    if (EVP_PKEY_keygen(ctx, &bob_keypair) <= 0) handleErrors();
    EVP_PKEY_CTX_free(ctx);

    // ---------------------------------------------------------
    // 3. Generate a random AES-128 bit (16 bytes) key and IV
    // ---------------------------------------------------------
    unsigned char aes_key[16];
    unsigned char iv[16];
    if (RAND_bytes(aes_key, sizeof(aes_key)) != 1) handleErrors();
    if (RAND_bytes(iv, sizeof(iv)) != 1) handleErrors();

    printf("[+] Generated AES-128 Key: ");
    for(int i=0; i<16; i++) printf("%02x", aes_key[i]);
    printf("\n");

    // ---------------------------------------------------------
    // 4. Encrypt the plaintext file with AES-128 in CFB mode
    // ---------------------------------------------------------
    f_msg = fopen("msg.txt", "rb");
    fseek(f_msg, 0, SEEK_END);
    long msg_len = ftell(f_msg);
    rewind(f_msg);
    
    unsigned char *plaintext = malloc(msg_len);
    fread(plaintext, 1, msg_len, f_msg);
    fclose(f_msg);

    EVP_CIPHER_CTX *cipher_ctx = EVP_CIPHER_CTX_new();
    if (!cipher_ctx) handleErrors();

    // Init AES-128-CFB
    if (EVP_EncryptInit_ex(cipher_ctx, EVP_aes_128_cfb128(), NULL, aes_key, iv) != 1) handleErrors();

    // CFB mode doesn't strictly need padding, but we allocate max possible block size extra
    unsigned char *ciphertext = malloc(msg_len + EVP_CIPHER_block_size(EVP_aes_128_cfb128()));
    int len, ciphertext_len;

    if (EVP_EncryptUpdate(cipher_ctx, ciphertext, &len, plaintext, msg_len) != 1) handleErrors();
    ciphertext_len = len;

    if (EVP_EncryptFinal_ex(cipher_ctx, ciphertext + len, &len) != 1) handleErrors();
    ciphertext_len += len;
    EVP_CIPHER_CTX_free(cipher_ctx);

    // Save IV + Ciphertext to encrypted_file.bin
    FILE *f_enc_file = fopen("encrypted_file.bin", "wb");
    fwrite(iv, 1, 16, f_enc_file); // Prepend IV
    fwrite(ciphertext, 1, ciphertext_len, f_enc_file);
    fclose(f_enc_file);
    printf("[+] Encrypted msg.txt into encrypted_file.bin\n");

    // ---------------------------------------------------------
    // 5. Encrypt the AES key using Bob's RSA public key (OAEP Padding)
    // ---------------------------------------------------------
    EVP_PKEY_CTX *rsa_enc_ctx = EVP_PKEY_CTX_new(bob_keypair, NULL);
    if (!rsa_enc_ctx) handleErrors();
    if (EVP_PKEY_encrypt_init(rsa_enc_ctx) <= 0) handleErrors();
    if (EVP_PKEY_CTX_set_rsa_padding(rsa_enc_ctx, RSA_PKCS1_OAEP_PADDING) <= 0) handleErrors();

    size_t enc_aes_key_len;
    // Determine buffer length
    if (EVP_PKEY_encrypt(rsa_enc_ctx, NULL, &enc_aes_key_len, aes_key, sizeof(aes_key)) <= 0) handleErrors();
    unsigned char *encrypted_aes_key = malloc(enc_aes_key_len);
    
    // Actually encrypt
    if (EVP_PKEY_encrypt(rsa_enc_ctx, encrypted_aes_key, &enc_aes_key_len, aes_key, sizeof(aes_key)) <= 0) handleErrors();
    EVP_PKEY_CTX_free(rsa_enc_ctx);

    FILE *f_enc_key = fopen("encrypted_aes_key.bin", "wb");
    fwrite(encrypted_aes_key, 1, enc_aes_key_len, f_enc_key);
    fclose(f_enc_key);
    printf("[+] Encrypted AES key into encrypted_aes_key.bin\n\n");


    printf("--- RECEIVER SIDE (BOB) ---\n");

    // ---------------------------------------------------------
    // 6. Decrypt the AES key using Bob's RSA private key
    // ---------------------------------------------------------
    EVP_PKEY_CTX *rsa_dec_ctx = EVP_PKEY_CTX_new(bob_keypair, NULL);
    if (!rsa_dec_ctx) handleErrors();
    if (EVP_PKEY_decrypt_init(rsa_dec_ctx) <= 0) handleErrors();
    if (EVP_PKEY_CTX_set_rsa_padding(rsa_dec_ctx, RSA_PKCS1_OAEP_PADDING) <= 0) handleErrors();

    size_t dec_aes_key_len;
    // Determine buffer length
    if (EVP_PKEY_decrypt(rsa_dec_ctx, NULL, &dec_aes_key_len, encrypted_aes_key, enc_aes_key_len) <= 0) handleErrors();
    unsigned char *decrypted_aes_key = malloc(dec_aes_key_len);

    // Actually decrypt
    if (EVP_PKEY_decrypt(rsa_dec_ctx, decrypted_aes_key, &dec_aes_key_len, encrypted_aes_key, enc_aes_key_len) <= 0) handleErrors();
    EVP_PKEY_CTX_free(rsa_dec_ctx);

    printf("[+] Decrypted AES Key: ");
    for(size_t i=0; i<dec_aes_key_len; i++) printf("%02x", decrypted_aes_key[i]);
    printf("\n");
    
    if (memcmp(aes_key, decrypted_aes_key, 16) == 0) {
        printf("[+] AES Key match verified: True\n");
    } else {
        printf("[-] AES Key match verified: False\n");
    }

    // ---------------------------------------------------------
    // 7. Use the decrypted AES key to decrypt the ciphertext
    // ---------------------------------------------------------
    f_enc_file = fopen("encrypted_file.bin", "rb");
    fseek(f_enc_file, 0, SEEK_END);
    long enc_file_len = ftell(f_enc_file);
    rewind(f_enc_file);

    unsigned char *received_file_data = malloc(enc_file_len);
    fread(received_file_data, 1, enc_file_len, f_enc_file);
    fclose(f_enc_file);

    unsigned char received_iv[16];
    memcpy(received_iv, received_file_data, 16);
    
    unsigned char *received_ciphertext = received_file_data + 16;
    int received_ciphertext_len = enc_file_len - 16;

    EVP_CIPHER_CTX *dec_cipher_ctx = EVP_CIPHER_CTX_new();
    if (!dec_cipher_ctx) handleErrors();

    if (EVP_DecryptInit_ex(dec_cipher_ctx, EVP_aes_128_cfb128(), NULL, decrypted_aes_key, received_iv) != 1) handleErrors();

    unsigned char *recovered_plaintext = malloc(received_ciphertext_len + EVP_CIPHER_block_size(EVP_aes_128_cfb128()));
    int dec_len, recovered_len;

    if (EVP_DecryptUpdate(dec_cipher_ctx, recovered_plaintext, &dec_len, received_ciphertext, received_ciphertext_len) != 1) handleErrors();
    recovered_len = dec_len;

    if (EVP_DecryptFinal_ex(dec_cipher_ctx, recovered_plaintext + dec_len, &dec_len) != 1) handleErrors();
    recovered_len += dec_len;
    EVP_CIPHER_CTX_free(dec_cipher_ctx);

    // ---------------------------------------------------------
    // 8. Recover the original plaintext and save
    // ---------------------------------------------------------
    FILE *f_rec = fopen("recovered_message.txt", "wb");
    fwrite(recovered_plaintext, 1, recovered_len, f_rec);
    fclose(f_rec);
    
    // Null terminate just for printing to console safely
    recovered_plaintext[recovered_len] = '\0';
    
    printf("[+] Decrypted file and saved to recovered_message.txt\n");
    printf("[+] Recovered Message content: %s\n", recovered_plaintext);

    // Cleanup memory
    EVP_PKEY_free(bob_keypair);
    free(plaintext);
    free(ciphertext);
    free(encrypted_aes_key);
    free(decrypted_aes_key);
    free(received_file_data);
    free(recovered_plaintext);

    return 0;
}
