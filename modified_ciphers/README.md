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
