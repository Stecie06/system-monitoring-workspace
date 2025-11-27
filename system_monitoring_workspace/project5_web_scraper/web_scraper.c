#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_URL_LENGTH 100
#define MAX_THREADS 5
#define MAX_RESULT_LENGTH 500

typedef struct {
    int thread_id;
    char url[MAX_URL_LENGTH];
    char result_file[50];
} ThreadData;

// Function to print separator line
void print_separator() {
    printf("==================================================\n");
}

// Function to simulate web request (since we can't do real HTTP in basic C)
void simulate_web_request(int thread_id, char* url, char* result_buffer) {
    printf(" Thread %d: Fetching %s\n", thread_id, url);
    
    // Simulate different response times based on thread ID
    if (thread_id % 2 == 0) {
        sleep(1);  // Fast response - 1 second
        snprintf(result_buffer, MAX_RESULT_LENGTH,
            "MULTI-THREADED WEB SCRAPER REPORT\n"
            "================================\n"
            "Thread ID: %d\n"
            "URL: %s\n"
            "Status:  SUCCESS\n"
            "Response Time: 1s\n"
            "Content Size: 1024 bytes\n"
            "Threads Active: Concurrent execution\n"
            "================================\n"
            "SUCCESS: Multi-threading demonstration complete\n",
            thread_id, url);
    } else {
        sleep(2);  // Slow response - 2 seconds
        snprintf(result_buffer, MAX_RESULT_LENGTH,
            "MULTI-THREADED WEB SCRAPER REPORT\n"
            "================================\n"
            "Thread ID: %d\n"
            "URL: %s\n"
            "Status:  SLOW RESPONSE\n"
            "Response Time: 2s\n"
            "Content Size: 2048 bytes\n"
            "Threads Active: Concurrent execution\n"
            "================================\n"
            "SUCCESS: Multi-threading demonstration complete\n",
            thread_id, url);
    }
}

// Thread function - this is what each thread executes
void* scrape_website(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    char result[MAX_RESULT_LENGTH];
    
    // Simulate web scraping
    simulate_web_request(data->thread_id, data->url, result);
    
    // Write result to file
    FILE* file = fopen(data->result_file, "w");
    if (file != NULL) {
        fputs(result, file);
        fclose(file);
        printf(" Thread %d: Completed - Saved to %s\n", data->thread_id, data->result_file);
    } else {
        printf(" Thread %d: Failed to create file %s\n", data->thread_id, data->result_file);
    }
    
    // Free the allocated memory for thread data
    free(data);
    
    return NULL;
}

// Function to get current timestamp
void get_timestamp(char* buffer, size_t size) {
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

int main() {
    printf("=========================================\n");
    printf("    MULTI-THREADED WEB SCRAPER (C)\n");
    printf("=========================================\n");
    printf("   Using POSIX Threads (pthreads)\n");
    printf("=========================================\n\n");
    
    // URLs to "scrape" (simulated)
    char* urls[MAX_THREADS] = {
        "https://httpbin.org/status/200",
        "https://jsonplaceholder.typicode.com/posts/1",
        "https://api.github.com",
        "https://httpbin.org/delay/1",
        "https://example.com"
    };
    
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    char timestamp[50];
    
    get_timestamp(timestamp, sizeof(timestamp));
    
    printf(" Starting %d threads for concurrent URL fetching...\n", MAX_THREADS);
    printf(" Start Time: %s\n\n", timestamp);
    
    // Clean up previous run files
    system("rm -f thread_*.txt");
    
    clock_t start_time = clock();
    
    // Create and start threads
    printf(" Creating threads...\n");
    for (int i = 0; i < MAX_THREADS; i++) {
        // Allocate memory for thread data
        ThreadData* data = (ThreadData*)malloc(sizeof(ThreadData));
        if (data == NULL) {
            printf(" Memory allocation failed for thread %d\n", i);
            continue;
        }
        
        data->thread_id = i;
        strncpy(data->url, urls[i], MAX_URL_LENGTH);
        snprintf(data->result_file, sizeof(data->result_file), "thread_result_%d.txt", i);
        
        printf("   → Thread %d: %s\n", i, urls[i]);
        
        // Create thread
        if (pthread_create(&threads[i], NULL, scrape_website, (void*)data) != 0) {
            printf(" Failed to create thread %d\n", i);
            free(data);
        }
    }
    
    printf("\n Waiting for all threads to complete...\n");
    printf("   (Threads are running concurrently in parallel)\n\n");
    
    // Wait for all threads to complete
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    clock_t end_time = clock();
    double total_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    printf("\n");
    print_separator();
    printf(" ALL THREADS COMPLETED!\n");
    print_separator();
    printf("⏱  Total execution time: %.2f seconds\n", total_time);
    printf("   (Sequential would take: ~%.1fs)\n", MAX_THREADS * 1.5);
    printf("   Parallel efficiency: %.1fx faster!\n", (MAX_THREADS * 1.5) / total_time);
    printf("\n");
    
    printf(" GENERATED FILES:\n");
    printf("-------------------\n");
    for (int i = 0; i < MAX_THREADS; i++) {
        char filename[50];
        snprintf(filename, sizeof(filename), "thread_result_%d.txt", i);
        if (access(filename, F_OK) == 0) {
            printf("    %s\n", filename);
        }
    }
    
    printf("\n🔍 SAMPLE OUTPUT (Thread 0):\n");
    printf("---------------------------\n");
    system("head -10 thread_result_0.txt");
    
    printf("\n LEARNING OBJECTIVES DEMONSTRATED:\n");
    printf("------------------------------------\n");
    printf(" POSIX threads (pthreads) implementation\n");
    printf(" Multi-threading with pthread_create()\n");
    printf(" Thread synchronization with pthread_join()\n");
    printf(" Concurrent execution demonstration\n");
    printf(" File I/O from multiple threads\n");
    printf(" Dynamic memory allocation for thread data\n");
    printf(" Performance comparison: Sequential vs Parallel\n");
    
    return 0;
}
