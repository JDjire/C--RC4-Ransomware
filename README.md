# RC4 File Encryptor & Decryptor

A C++ implementation of RC4 file encryption and decryption.

## Files

```text
rc4_encryptor.cpp
rc4_decryptor.cpp
file.txt
```

## Compile

```bash
g++ rc4_encryptor.cpp -o rc4_encryptor
g++ rc4_decryptor.cpp -o rc4_decryptor
```

## Encrypt

Make sure `file.txt` contains the original data, then run:

```bash
./rc4_encryptor
```

The contents of `file.txt` will be encrypted.

To view the encrypted binary data:

```bash
xxd file.txt | head
```

## Decrypt

Run:

```bash
./rc4_decryptor
```

This restores the original contents of `file.txt`.

## Verify

Compare the restored file with a backup of the original:

```bash
sha256sum file.txt original.txt
```

The hashes should match.

## Note

RC4 is used for educational purposes only and is not recommended for modern cryptographic applications.
