# Classical Cipher C Programs

This folder contains standalone C programs for:

- Caesar Cipher
- Monoalphabetic Cipher
- Vigenère Cipher
- Hill Cipher (2x2)
- Single Columnar Transposition
- Double Columnar Transposition
- Playfair Cipher
- AES
- DES
- DES with MD5 Integrity Check
- Hybrid Encryption (RSA + AES)

## Compile

For the classical ciphers:

```bash
gcc -std=c11 caesar.c -o caesar
gcc -std=c11 monoalphabetic.c -o monoalphabetic
gcc -std=c11 vigenere.c -o vigenere
gcc -std=c11 hill.c -o hill
gcc -std=c11 single_columnar_transposition.c -o single_columnar_transposition
gcc -std=c11 double_columnar_transposition.c -o double_columnar_transposition
gcc -std=c11 playfair.c -o playfair
```

For AES and DES:

```bash
gcc -std=c11 aes.c -lcrypto -o aes
gcc -std=c11 des.c -lcrypto -o des
```

For DES with MD5 Integrity Check:

```bash
gcc des_md5.c -o des_md5 -lssl -lcrypto
```

For Hybrid Encryption (RSA-2048 + AES-128):

```bash
gcc hybrid.c -o hybrid -lssl -lcrypto
```

On Ubuntu/Debian, install OpenSSL headers if needed:

```bash
sudo apt update
sudo apt install libssl-dev
```

## Run

Examples:

```bash
./caesar
./monoalphabetic
./vigenere
./hill
./single_columnar_transposition
./double_columnar_transposition
./playfair
./aes
./des
./des_md5
./hybrid
```

Each program asks for user input at runtime. Nothing is hardcoded.

## Hybrid Encryption (hybrid.c)

**Overview:** Implements modern hybrid encryption combining RSA-2048 and AES-128-CFB for secure message transmission.

**Features:**
- **Sender (Alice):** Creates plaintext, generates RSA 2048-bit key pair for recipient (Bob), generates random AES-128 key and IV, encrypts message with AES-128-CFB, encrypts AES key with Bob's RSA public key (OAEP padding)
- **Receiver (Bob):** Decrypts AES key using RSA private key, decrypts the message using recovered AES key

**Output Files:**
- `msg.txt` - Original plaintext message
- `encrypted_file.bin` - IV + encrypted message
- `encrypted_aes_key.bin` - AES key encrypted with RSA public key
- `recovered_message.txt` - Decrypted plaintext (verification)

**Prerequisites:** OpenSSL development headers (`libssl-dev` on Ubuntu/Debian)

**Compilation & Execution:**
```bash
gcc hybrid.c -o hybrid -lssl -lcrypto
./hybrid
```

## DES-ECB & MD5 Integrity Check (des_md5.c)

⚠️ **SECURITY WARNING:** DES (Data Encryption Standard) and MD5 (Message Digest Algorithm 5) are **cryptographically broken and obsolete**. They are included for **educational purposes only** to understand historical cryptographic foundations. 

**Never use DES or MD5 in production systems.** Modern alternatives:
- Replace DES with **AES** (Advanced Encryption Standard)
- Replace MD5 with **SHA-256, SHA-3, or BLAKE2**

⚠️ **ECB (Electronic Codebook) Mode:** Also insecure—identical plaintext blocks produce identical ciphertext blocks, revealing data patterns. Use CBC, CTR, or GCM mode instead.

**Overview:** Demonstrates DES encryption/decryption and MD5-based file integrity verification (including tampering detection).

**Features:**
- **DES-ECB Encryption:** Encrypts plaintext using 8-byte key and ECB mode
- **DES-ECB Decryption:** Recovers original plaintext using the same key
- **MD5 Hashing:** Computes MD5 digest of files for integrity checking
- **Tampering Detection:** Appends data to file and verifies hash mismatch (demonstrates avalanche effect)

**Output Files:**
- `msg.txt` - Original message (then modified for tampering simulation)
- `encrypted_des.bin` - DES-encrypted ciphertext
- Console output shows original/tampered MD5 digests and integrity check result

**Compilation & Execution:**
```bash
gcc des_md5.c -o des_md5 -lssl -lcrypto
./des_md5
```

**Educational Value:** This program illustrates:
- EVP cipher context initialization and finalization
- Stream-based encryption/decryption with update/final pattern
- Hash computation over file streams
- Avalanche effect: Single-byte change → completely different hash
- Why integrity checks fail when data is tampered with
