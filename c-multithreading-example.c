#include <stdio.h>
#include <windows.h>
#include <process.h>

#define NUM_THREADS 5
#define MAX_FIB 40

// Structure to pass data to threads
typedef struct {
    int thread_id;
    int fib_number;
    unsigned long long result;
} thread_data_t;

// Mutex for thread synchronization
HANDLE mutex;

// Fibonacci function (recursive, inefficient for demonstration)
unsigned long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Thread function
unsigned __stdcall thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    
    // Calculate Fibonacci number
    data->result = fibonacci(data->fib_number);
    
    // Use mutex to safely print output
    WaitForSingleObject(mutex, INFINITE);
    printf("Thread %d: Fibonacci(%d) = %llu\n", 
           data->thread_id, data->fib_number, data->result);
    ReleaseMutex(mutex);
    
    return 0;
}

int main() {
    HANDLE threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    
    printf("C Multithreading Example - Windows Thread API\n");
    printf("=============================================\n\n");
    
    // Create mutex
    mutex = CreateMutex(NULL, FALSE, NULL);
    if (mutex == NULL) {
        printf("Failed to create mutex\n");
        return 1;
    }
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].fib_number = MAX_FIB - (i * 5); // Different numbers for each thread
        thread_data[i].result = 0;
        
        threads[i] = (HANDLE)_beginthreadex(
            NULL,           // Default security
            0,              // Default stack size
            thread_function,// Thread function
            &thread_data[i],// Argument to thread function
            0,              // Run immediately
            NULL            // Don't need thread ID
        );
        
        if (threads[i] == NULL) {
            printf("Failed to create thread %d\n", i + 1);
            return 1;
        }
    }
    
    printf("Created %d threads. Waiting for completion...\n\n", NUM_THREADS);
    
    // Wait for all threads to complete
    WaitForMultipleObjects(NUM_THREADS, threads, TRUE, INFINITE);
    
    printf("\nAll threads completed!\n");
    
    // Clean up
    for (int i = 0; i < NUM_THREADS; i++) {
        CloseHandle(threads[i]);
    }
    CloseHandle(mutex);
    
    return 0;
}
