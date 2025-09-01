#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "doubly_linked_list.h"
#include "cJSON.h"

#ifdef _WIN32
#include <windows.h> // Required for Sleep() on Windows
#else
#include <unistd.h>  // Required for sleep() on Unix-like systems
#endif

void delay_seconds(unsigned int seconds) {
#ifdef _WIN32
    Sleep(seconds * 1000); // Sleep takes milliseconds on Windows
#else
    sleep(seconds);        // sleep takes seconds on Unix-like systems
#endif
}

//// Simulated scheduling entity
//struct sched_entity {
//    int priority;
//    long runtime;
//};
//
//// Simulated file structure
//struct files_struct {
//    int num_open_files;
//    char* file_names[10];
//};
//
//// Simulated memory management structure
//struct mm_struct {
//    size_t address_space_size;
//    void* start_address;
//};
// 
#ifndef PROCESS_CONTROL_BLOCK_H
#define PROCESS_CONTROL_BLOCK_H

// Forward declarations for referenced structs
struct sched_entity {
    int priority;
    long runtime;
};

struct files_struct {
    int num_open_files;
    char* file_names[10];
};

struct mm_struct {
    long address_space_size;
    void* start_address;
};

// PCB structure
typedef struct process_control_block {
    long state;                         // Process state
    struct sched_entity se;             // Scheduling info
    struct process_control_block* parent;// Parent process
    struct process_control_block* children[10]; // Array of children
    int num_children;
    struct files_struct* files;         // Open files
    struct mm_struct* mm;               // Memory space
    int pid;                            // Process ID
    char name[32];                      // Process name
} process_control_block;

#endif // PROCESS_CONTROL_BLOCK_H
//
//// PCB structure
//struct process_control_block {
//    long state;                         // Process state
//    struct sched_entity se;              // Scheduling info
//    struct process_control_block* parent;// Parent process
//    struct process_control_block* children[10]; // Array of children
//    int num_children;
//    struct files_struct* files;          // Open files
//    struct mm_struct* mm;                // Memory space
//    int pid;                             // Process ID
//    char name[32];                       // Process name
//};

// Function to create a process
struct process_control_block* create_process(int pid, const char* name, struct process_control_block* parent, long state, int priority, long runtime) {
    struct process_control_block* pcb = malloc(sizeof(struct process_control_block));
    pcb->state = state; // e.g. 1 = running
    pcb->se.priority = priority;
    pcb->se.runtime = runtime;
    pcb->parent = parent;
    pcb->num_children = 0;
    pcb->files = malloc(sizeof(struct files_struct));
    pcb->files->num_open_files = 2;
    pcb->files->file_names[0] = _strdup("stdin");
    pcb->files->file_names[1] = _strdup("stdout");
    pcb->mm = malloc(sizeof(struct mm_struct));
    pcb->mm->address_space_size = 4096;
    pcb->mm->start_address = pcb; // Just for demo
    pcb->pid = pid;
    strncpy_s(pcb->name, sizeof(pcb->name), name, _TRUNCATE);
    pcb->name[31] = '\0';
    return pcb;
}

// Cleanup function
void free_process(struct process_control_block* pcb) {
    for (int i = 0; i < pcb->files->num_open_files; ++i) {
        free(pcb->files->file_names[i]);
    }
    free(pcb->files);
    free(pcb->mm);
    free(pcb);
}

// Helper function to read the whole file into a string
char* read_file_to_string(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    rewind(f);
    char* data = (char*)malloc(len + 1);
    if (!data) {
        fclose(f);
        return NULL;
    }
    fread(data, 1, len, f);
    data[len] = '\0';
    fclose(f);
    return data;
}

// Create new PCB node
process_control_block* create_pcb_from_json(cJSON* proc_json) {
    process_control_block* pcb = malloc(sizeof(process_control_block));
    if (!pcb) return NULL;
    pcb->pid = cJSON_GetObjectItem(proc_json, "pid")->valueint;

    const cJSON* name_item = cJSON_GetObjectItem(proc_json, "name");
    strncpy_s(pcb->name, sizeof(pcb->name), name_item->valuestring, _TRUNCATE);
    pcb->name[sizeof(pcb->name) - 1] = '\0';

    pcb->state = cJSON_GetObjectItem(proc_json, "state")->valueint;
    pcb->se.priority = cJSON_GetObjectItem(proc_json, "priority")->valueint;
    pcb->se.runtime = cJSON_GetObjectItem(proc_json, "runtime")->valueint;
    //pcb->next = NULL;
    return pcb;
}

int main() {

    char* json_data = read_file_to_string("processes.json");
    if (!json_data) {
        printf("Could not read file\n");
        return 1;
    }

    cJSON* root = cJSON_Parse(json_data);
    if (!root) {
        printf("Error parsing JSON\n");
        free(json_data);
        return 1;
    }

    Node* head = NULL; // Start with empty list

    // root is an array of processes
    int num_processes = cJSON_GetArraySize(root);
    for (int i = 0; i < num_processes; i++) {
        cJSON* proc_json = cJSON_GetArrayItem(root, i);
        process_control_block* pcb = create_pcb_from_json(proc_json);
        append(&head, pcb);
    }

    // Done: head now points to your doubly linked list

    // Free memory
    cJSON_Delete(root);
    free(json_data);
    // Free your list as needed...

    return 0;

	/*char* json_data = read_file_to_string("processes.json");

    Node* process_node = CreateProcess(create_pcb_from_json(json_data));*/
    // Create a single process named "init"
 //   struct process_control_block* init_proc = create_process(1, "init", NULL);

 //   printf("Process 1\n");
 //   // Print some process information
 //   printf("Process Name: %s\n", init_proc->name);
 //   printf("PID: %d\n", init_proc->pid);
 //   printf("State: %ld\n", init_proc->state);
 //   printf("Priority: %d\n", init_proc->se.priority);
 //   printf("Parent: %p\n", (void*)init_proc->parent);
 //   printf("Num open files: %d\n", init_proc->files->num_open_files);
 //   for (int i = 0; i < init_proc->files->num_open_files; ++i) {
 //       printf("  File %d: %s\n", i, init_proc->files->file_names[i]);
 //   }

 //   printf("Address space: %p\n", init_proc);
 //   printf("Address space size: %zu\n\n", init_proc->mm->address_space_size);

 //   Node* process_node = createNode(init_proc);


 //   // Create a single process named "init"
 //   struct process_control_block* second_proc = create_process(2, "second", init_proc);

 //   printf("Process 2\n");

 //   // Print some process information
 //   printf("Process Name: %s\n", second_proc->name);
 //   printf("PID: %d\n", second_proc->pid);
 //   printf("State: %ld\n", second_proc->state);
 //   printf("Priority: %d\n", second_proc->se.priority);
 //   printf("Parent: %p\n", (void*)second_proc->parent);
 //   printf("Num open files: %d\n", second_proc->files->num_open_files);
 //   for (int i = 0; i < second_proc->files->num_open_files; ++i) {
 //       printf("  File %d: %s\n", i, second_proc->files->file_names[i]);
 //   }
 //   printf("Address space size: %zu\n", second_proc->mm->address_space_size);

	//append(&process_node, second_proc);

	//printList(process_node);
	

    // Cleanup
    free_process(json_data);
	//free_process(second_proc);
 //   freeList(process_node);
    return 0;
}