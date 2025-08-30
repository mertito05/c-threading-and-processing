#include <stdio.h>
#include <windows.h>
#include <process.h>

#define NUM_PROCESSES 3

// Structure to pass data to processes
typedef struct {
    int process_id;
    int start_num;
    int end_num;
    int prime_count;
} process_data_t;

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return 0;
        }
    }
    return 1;
}

// Process function
void process_function(void* arg) {
    process_data_t* data = (process_data_t*)arg;
    
    printf("Process %d: Finding primes between %d and %d\n", 
           data->process_id, data->start_num, data->end_num);
    
    data->prime_count = 0;
    for (int i = data->start_num; i <= data->end_num; i++) {
        if (is_prime(i)) {
            data->prime_count++;
            printf("Process %d found prime: %d\n", data->process_id, i);
        }
    }
    
    printf("Process %d completed. Found %d primes.\n", 
           data->process_id, data->prime_count);
}

int main() {
    HANDLE processes[NUM_PROCESSES];
    process_data_t process_data[NUM_PROCESSES];
    char cmd_line[100];
    
    printf("C Multiprocessing Example - Windows Process API\n");
    printf("===============================================\n\n");
    
    int range_start = 1;
    int range_end = 100;
    int range_per_process = (range_end - range_start + 1) / NUM_PROCESSES;
    
    // Create processes
    for (int i = 0; i < NUM_PROCESSES; i++) {
        process_data[i].process_id = i + 1;
        process_data[i].start_num = range_start + (i * range_per_process);
        process_data[i].end_num = (i == NUM_PROCESSES - 1) ? 
                                 range_end : 
                                 process_data[i].start_num + range_per_process - 1;
        process_data[i].prime_count = 0;
        
        // Create command line for the new process
        snprintf(cmd_line, sizeof(cmd_line), 
                "c-multiprocessing-child %d %d %d", 
                process_data[i].process_id,
                process_data[i].start_num,
                process_data[i].end_num);
        
        STARTUPINFO si;
        PROCESS_INFORMATION pi;
        
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));
        
        // Start the child process
        if (!CreateProcess(
            NULL,           // No module name (use command line)
            cmd_line,       // Command line
            NULL,           // Process handle not inheritable
            NULL,           // Thread handle not inheritable
            FALSE,          // Set handle inheritance to FALSE
            0,              // No creation flags
            NULL,           // Use parent's environment block
            NULL,           // Use parent's starting directory
            &si,            // Pointer to STARTUPINFO structure
            &pi)            // Pointer to PROCESS_INFORMATION structure
        ) {
            printf("Failed to create process %d. Error: %d\n", i + 1, GetLastError());
            return 1;
        }
        
        processes[i] = pi.hProcess;
        CloseHandle(pi.hThread); // Close thread handle as we don't need it
        
        printf("Created process %d to find primes from %d to %d\n",
               i + 1, process_data[i].start_num, process_data[i].end_num);
    }
    
    printf("\nWaiting for all processes to complete...\n\n");
    
    // Wait for all processes to complete
    WaitForMultipleObjects(NUM_PROCESSES, processes, TRUE, INFINITE);
    
    printf("All processes completed!\n");
    
    // Clean up
    for (int i = 0; i < NUM_PROCESSES; i++) {
        CloseHandle(processes[i]);
    }
    
    return 0;
}

// Child process entry point (this would typically be in a separate file)
int main_child(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Usage: %s <process_id> <start_num> <end_num>\n", argv[0]);
        return 1;
    }
    
    process_data_t data;
    data.process_id = atoi(argv[1]);
    data.start_num = atoi(argv[2]);
    data.end_num = atoi(argv[3]);
    
    process_function(&data);
    return 0;
}
