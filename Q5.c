#include <stdio.h>
#include <string.h>

// functions
void encodeMessage(char msg[]);
void decodeMessage(char msg[]);
void reverseString(char str[]);
char toggleBits(char ch);

int main() {
    char message[200];
    int choice;

    printf("=== TCS Secure Message Utility ===\n");

    while (1) {
        printf("\nMenu:\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 3) {
            printf("\nExiting program... Goodbye!\n");
            break;
        }

        printf("\nEnter message: ");
        scanf(" %[^\n]", message);  //includes spaces

        if (choice == 1) {
            encodeMessage(message);
            printf("\nEncoded Message: %s\n", message);
        } 
        else if (choice == 2) {
            decodeMessage(message);
            printf("\nDecoded Message: %s\n", message);
        } 
        else {
            printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}

void encodeMessage(char msg[]) {
    reverseString(msg);
    int i;
    for (i = 0; msg[i] != '\0'; i++) {
        msg[i] = toggleBits(msg[i]);
    }
}

void decodeMessage(char msg[]) {
    int i;
    for (i = 0; msg[i] != '\0'; i++) {
        msg[i] = toggleBits(msg[i]);
    }
    reverseString(msg);
}

void reverseString(char str[]) {
    int len = 0, i;
    while (str[len] != '\0') {
        len++;
    }

    for (i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

char toggleBits(char ch) {
    ch = ch ^ 2;   // Toggle 2nd bit 
    ch = ch ^ 16;  // Toggle 5th bit 
    return ch;
}
