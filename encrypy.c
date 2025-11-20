#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 1000

// Function to encrypt text
void encrypt(char plain[], char cipher[], int key) {
    int i, j = 0;
    for (i = 0; plain[i] != '\0'; i++) {
        if (isalpha(plain[i])) {  
            char ch = toupper(plain[i]); // convert to uppercase
            cipher[j++] = ((ch - 'A' + key) % 26) + 'A';
        }
    }
    cipher[j] = '\0';
}

// Function to decrypt text
void decrypt(char cipher[], char plain[], int key) {
    int i, j = 0;
    for (i = 0; cipher[i] != '\0'; i++) {
        if (isalpha(cipher[i])) {
            char ch = toupper(cipher[i]);
            plain[j++] = ((ch - 'A' - key + 26) % 26) + 'A';
        }
    }
    plain[j] = '\0';
}

int main() {
    char plain[MAX], cipher[MAX];
    int key;

    printf("=== Caesar Cipher Encryption & Decryption ===\n\n");

    // Input text
    printf("Enter the plain text: ");
    fgets(plain, MAX, stdin);

    // Remove newline from fgets
    plain[strcspn(plain, "\n")] = '\0';

    // Input key
    do {
        printf("Enter key (1-25): ");
        scanf("%d", &key);
        if (key < 1 || key > 25)
            printf("Invalid! Key must be between 1 and 25.\n");
    } while (key < 1 || key > 25);

    // Encrypt
    encrypt(plain, cipher, key);
    printf("\nEncrypted text: %s\n", cipher);

    // Decrypt
    decrypt(cipher, plain, key);
    printf("Decrypted text: %s\n", plain);

    return 0;
}