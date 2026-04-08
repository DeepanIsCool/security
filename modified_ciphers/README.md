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
```

Each program asks for user input at runtime. Nothing is hardcoded.
