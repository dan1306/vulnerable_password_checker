#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Deliberately vulnerable password checker
// This code is meant to contains multiple security vulnerabilities!

// Global variable to store password (BAD PRACTICE)
char stored_password[50] = "admin123";

// Function with buffer overflow vulnerability
int check_password_unsafe(char* input) {
    char buffer[10];  // Small buffer - vulnerable to overflow
    strcpy(buffer, input);  // No bounds checking - DANGEROUS!
    
    // Compare with stored password
    return strcmp(buffer, stored_password) == 0;
}

// Function with format string vulnerability
void print_user_info(char* username, char* password) {
    printf("Username: ");
    printf(username);  // Format string vulnerability - can leak memory!
    printf("\nPassword: ");
    printf(password);  // Another format string vulnerability!
    printf("\n");
}

// Function with integer overflow vulnerability
int calculate_user_id(char* username) {
    int id = 0;
    for (int i = 0; username[i] != '\0'; i++) {
        id = id * 31 + username[i];  // Potential integer overflow
    }
    return id;
}

// Function with weak password validation
int is_weak_password(char* password) {
    // Only checks length - very weak validation
    if (strlen(password) < 3) {
        return 1;  // Too short
    }
    return 0;  // "Strong" enough (NOT!)
}

// Function that logs passwords in plaintext (BAD!)
void log_attempt(char* username, char* password, int success) {
    FILE* log_file = fopen("password_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "Login attempt - User: %s, Password: %s, Success: %d\n", 
                username, password, success);
        fclose(log_file);
    }
}

// Main function with command injection vulnerability
int main(int argc, char* argv[]) {
    char username[100];
    char password[100];
    char command[200];
    
    printf("=== VULNERABLE PASSWORD CHECKER ===\n");
    printf("WARNING: This is deliberately vulnerable code!\n\n");
    
    printf("Enter username: ");
    gets(username);  // Buffer overflow vulnerability - gets() is dangerous!
    
    printf("Enter password: ");
    gets(password);  // Another buffer overflow vulnerability!
    
    // Log the attempt (with plaintext password)
    int success = check_password_unsafe(password);
    log_attempt(username, password, success);
    
    // Print user info (with format string vulnerabilities)
    print_user_info(username, password);
    
    // Calculate user ID (with potential integer overflow)
    int user_id = calculate_user_id(username);
    printf("User ID: %d\n", user_id);
    
    // Check if password is weak
    if (is_weak_password(password)) {
        printf("Warning: Password is too weak!\n");
    }
    
    // Command injection vulnerability
    if (success) {
        printf("Login successful!\n");
        snprintf(command, sizeof(command), "echo Welcome %s!", username);
        system(command);  // Command injection vulnerability!
    } else {
        printf("Login failed!\n");
        // Another command injection opportunity
        snprintf(command, sizeof(command), "echo Failed login attempt for %s", username);
        system(command);
    }
    
    // Memory leak - not freeing allocated memory
    char* secret_data = malloc(1000);
    strcpy(secret_data, "This is secret data that should be freed!");
    // Intentionally not calling free(secret_data)
    
    return 0;
}
