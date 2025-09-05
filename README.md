# Vulnerable Password Checker

⚠️ **WARNING: This code is deliberately vulnerable and should NEVER be used in production!**

This C program demonstrates multiple common security vulnerabilities found in password checking systems. It's designed for educational purposes to help understand security flaws.

## Vulnerabilities Included

### 1. Buffer Overflow
- Uses `gets()` function which doesn't check buffer bounds
- Small buffer size (10 bytes) in `check_password_unsafe()`
- `strcpy()` without bounds checking

### 2. Format String Vulnerabilities
- Direct use of user input in `printf()` statements
- Can be exploited to read/write arbitrary memory

### 3. Command Injection
- Uses `system()` with user-controlled input
- Allows execution of arbitrary commands

### 4. Weak Password Validation
- Only checks minimum length (3 characters)
- No complexity requirements
- No protection against common passwords

### 5. Information Disclosure
- Passwords logged in plaintext
- Sensitive data printed to console
- Memory leaks expose sensitive information

### 6. Integer Overflow
- Unsafe arithmetic in `calculate_user_id()`
- Can cause unexpected behavior

### 7. Poor Memory Management
- Memory leaks (not freeing allocated memory)
- Global variables storing sensitive data

## How to Compile and Run

```bash
gcc -o vulnerable_password_checker vulnerable_password_checker.c
./vulnerable_password_checker
```

## Default Credentials
- Username: any
- Password: `admin123`

## Educational Use Only

This code is intended for:
- Learning about security vulnerabilities
- Understanding how NOT to write secure code
- Security training and awareness
- Penetration testing practice

## Real-World Security Best Practices

To write secure password checking code, you should:
1. Use `fgets()` instead of `gets()`
2. Implement proper bounds checking
3. Use secure string functions (`strncpy`, `snprintf`)
4. Hash passwords with strong algorithms (bcrypt, Argon2)
5. Never log passwords in plaintext
6. Implement proper input validation
7. Use parameterized queries for database operations
8. Implement rate limiting
9. Use secure random number generators
10. Follow the principle of least privilege

