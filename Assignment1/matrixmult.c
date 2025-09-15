/**
 * Description: Matrix multiplication program - File I/O and input validation
 * Author names: [Your Name]
 * Author emails: [Your Email]
 * Last modified date: [Current Date]
 * Creation date: [Current Date]
 **/

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 
 /**
  * Validates that exactly 3 file arguments are provided
  * Input: argc (argument count), argv (argument vector)
  * Returns: 0 on success, 1 on failure
  */
 int validate_arguments(int argc, char* argv[]) {
     if (argc != 4) {  // Program name + 3 files = 4 total
         fprintf(stderr, "error: expecting exactly 3 files as input\n");
         fprintf(stderr, "Terminating, exit code 1.\n");
         return 1;
     }
     return 0;
 }
 
 /**
  * Opens a file and checks for errors
  * Input: filename (string)
  * Returns: FILE pointer on success, exits program on failure
  */
 FILE* open_file(char* filename) {
     FILE* fp = fopen(filename, "r");
     
     if (fp == NULL) {
         fprintf(stderr, "error: cannot open file %s\n", filename);
         fprintf(stderr, "Terminating, exit code 1.\n");
         exit(1);
     }
     
     return fp;
 }
 
 /**
  * Closes a file safely
  * Input: FILE pointer
  */
 void close_file(FILE* fp) {
     if (fp != NULL) {
         fclose(fp);
     }
 }
 
 /**
  * Parses integers from a space-separated line
  * Input: line (string), numbers (array to fill), max_numbers
  * Returns: count of numbers actually read
  */
 int parse_line_to_numbers(char* line, int numbers[], int max_numbers) {
     int count = 0;
     char* current_pos = line;
     int number;
     int chars_read;
     
     // sscanf with %n gives us how many characters were consumed
     while (count < max_numbers && 
            sscanf(current_pos, "%d%n", &number, &chars_read) == 1) {
         numbers[count] = number;
         count++;
         current_pos += chars_read;  // Move to next number
     }
     
     return count;
 }
 
 /**
  * Initializes a 1x3 matrix with zeros
  * Input: matrix array
  */
 void zero_matrix_1x3(int matrix[1][3]) {
     for (int i = 0; i < 1; i++) {
         for (int j = 0; j < 3; j++) {
             matrix[i][j] = 0;
         }
     }
 }
 
 /**
  * Initializes a 3x5 matrix with zeros
  * Input: matrix array
  */
 void zero_matrix_3x5(int matrix[3][5]) {
     for (int i = 0; i < 3; i++) {
         for (int j = 0; j < 5; j++) {
             matrix[i][j] = 0;
         }
     }
 }
 
 /**
  * Initializes a 1x5 matrix with zeros
  * Input: matrix array
  */
 void zero_matrix_1x5(int matrix[1][5]) {
     for (int i = 0; i < 1; i++) {
         for (int j = 0; j < 5; j++) {
             matrix[i][j] = 0;
         }
     }
 }
 
 /**
  * Reads matrix A from file into 1x3 array
  * Input: filename, matrix array
  * Returns: 0 on success, 1 on failure
  */
 int read_matrix_A(char* filename, int matrix[1][3]) {
     FILE* fp = open_file(filename);
     
     // Initialize with zeros first!
     zero_matrix_1x3(matrix);
     
     char buffer[256];
     
     // Read first line only (since A is 1x3)
     if (fgets(buffer, sizeof(buffer), fp) != NULL) {
         // Remove newline
         if (buffer[strlen(buffer) - 1] == '\n') {
             buffer[strlen(buffer) - 1] = '\0';
         }
         
         int numbers[3];  // Temporary array
         int count = parse_line_to_numbers(buffer, numbers, 3);
         
         // Copy up to 3 numbers to matrix
         for (int j = 0; j < count && j < 3; j++) {
             matrix[0][j] = numbers[j];
         }
         // Rest remain zero (already initialized)
     }
     
     close_file(fp);
     return 0;
 }
 
 /**
  * Reads matrix W from file into 3x5 array
  * Input: filename, matrix array
  * Returns: 0 on success, 1 on failure
  */
 int read_matrix_W(char* filename, int matrix[3][5]) {
     FILE* fp = open_file(filename);
     
     // Initialize with zeros first!
     zero_matrix_3x5(matrix);
     
     char buffer[256];
     int row = 0;
     
     // Read up to 3 rows
     while (row < 3 && fgets(buffer, sizeof(buffer), fp) != NULL) {
         // Remove newline
         if (buffer[strlen(buffer) - 1] == '\n') {
             buffer[strlen(buffer) - 1] = '\0';
         }
         
         int numbers[5];  // Temporary array
         int count = parse_line_to_numbers(buffer, numbers, 5);
         
         // Copy up to 5 numbers to this row
         for (int j = 0; j < count && j < 5; j++) {
             matrix[row][j] = numbers[j];
         }
         // Rest of row remains zero
         
         row++;
     }
     // If file has fewer than 3 rows, remaining rows stay zero
     
     close_file(fp);
     return 0;
 }
 
 /**
  * Reads matrix B from file into 1x5 array
  * Input: filename, matrix array
  * Returns: 0 on success, 1 on failure
  */
 int read_matrix_B(char* filename, int matrix[1][5]) {
     FILE* fp = open_file(filename);
     
     // Initialize with zeros first!
     zero_matrix_1x5(matrix);
     
     char buffer[256];
     
     // Read first line only (since B is 1x5)
     if (fgets(buffer, sizeof(buffer), fp) != NULL) {
         // Remove newline
         if (buffer[strlen(buffer) - 1] == '\n') {
             buffer[strlen(buffer) - 1] = '\0';
         }
         
         int numbers[5];  // Temporary array
         int count = parse_line_to_numbers(buffer, numbers, 5);
         
         // Copy up to 5 numbers to matrix
         for (int j = 0; j < count && j < 5; j++) {
             matrix[0][j] = numbers[j];
         }
         // Rest remain zero
     }
     
     close_file(fp);
     return 0;
 }
 
 // PLACEHOLDER FUNCTIONS FOR PERSON 2 TO REPLACE(replace this mariam):
 
 /**
  * This function performs a multiplication (dot product) of two matrices
  * Assumption: A is 1x3, W is 3x5, result is 1x5
  * Input parameters: A, W, result
  * Returns: void (result stored in result array)
  * TODO: Person 2 will implement this
  */
 void matrix_multiply(int A[1][3], int W[3][5], int result[1][5]) {
     printf("DEBUG: matrix_multiply called (Person 2 TODO)\n");
     // Placeholder: just fill with dummy values for testing
     for (int i = 0; i < 5; i++) {
         result[0][i] = i + 1; // Dummy values: 1, 2, 3, 4, 5
     }
 }
 
 /**
  * This function performs matrix addition
  * Assumption: temp and B are 1x5, result is 1x5
  * Input parameters: temp, B, result
  * Returns: void (result stored in result array)
  * TODO: Person 2 will implement this
  */
 void matrix_add(int temp[1][5], int B[1][5], int result[1][5]) {
     printf("DEBUG: matrix_add called (Person 2 TODO)\n");
     // Placeholder: just add temp + B for testing
     for (int i = 0; i < 5; i++) {
         result[0][i] = temp[0][i] + B[0][i];
     }
 }
 
 /**
  * This function prints the final result in required format
  * Input parameters: file names and result matrix
  * Returns: void
  * TODO: Person 2 will implement proper formatting
  */
 void print_result(char* file1, char* file2, char* file3, int result[1][5]) {
     printf("DEBUG: print_result called (Person 2 TODO)\n");
     printf("Result of %s*%s+%s = [ ", file1, file2, file3);
     for (int i = 0; i < 5; i++) {
         printf("%d ", result[0][i]);
     }
     printf("]\n");
 }
 
 // DEBUGGING FUNCTIONS (you can remove these later):
 
 /**
  * Debug function to print matrix A
  */
 void debug_print_A(int matrix[1][3]) {
     printf("DEBUG - Matrix A (1x3): [ ");
     for (int j = 0; j < 3; j++) {
         printf("%d ", matrix[0][j]);
     }
     printf("]\n");
 }
 
 /**
  * Debug function to print matrix W
  */
 void debug_print_W(int matrix[3][5]) {
     printf("DEBUG - Matrix W (3x5):\n");
     for (int i = 0; i < 3; i++) {
         printf("  [ ");
         for (int j = 0; j < 5; j++) {
             printf("%d ", matrix[i][j]);
         }
         printf("]\n");
     }
 }
 
 /**
  * Debug function to print matrix B
  */
 void debug_print_B(int matrix[1][5]) {
     printf("DEBUG - Matrix B (1x5): [ ");
     for (int j = 0; j < 5; j++) {
         printf("%d ", matrix[0][j]);
     }
     printf("]\n");
 }
 
 /**
  * Main function - orchestrates the entire program
  */
 int main(int argc, char* argv[]) {
     // Step 1: Validate command line arguments
     if (validate_arguments(argc, argv) != 0) {
         exit(1);
     }
     
     // Step 2: Declare matrices
     int A[1][3], W[3][5], B[1][5];
     int temp_result[1][5], final_result[1][5];
     
     // Step 3: Read matrices from files
     if (read_matrix_A(argv[1], A) != 0) {
         exit(1);
     }
     
     if (read_matrix_W(argv[2], W) != 0) {
         exit(1);
     }
     
     if (read_matrix_B(argv[3], B) != 0) {
         exit(1);
     }
     
     // Step 4: Debug - print what we read (remove this later)
     printf("=== DEBUG: File reading successful ===\n");
     debug_print_A(A);
     debug_print_W(W);
     debug_print_B(B);
     printf("=====================================\n");
     
     // Step 5: Call matrix operations (Person 2's functions)
     matrix_multiply(A, W, temp_result);
     matrix_add(temp_result, B, final_result);
     print_result(argv[1], argv[2], argv[3], final_result);
     
     return 0;
 }