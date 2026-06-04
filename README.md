Memory Management in Linked Lists
Introduction to Memory Management
Memory management is the process of allocating, organizing, using, and releasing memory efficiently during program execution. Linked lists rely heavily on memory management because nodes are created and deleted dynamically.
Arrays vs Linked Lists
Arrays have fixed size and contiguous memory allocation. Linked lists have dynamic size and non-contiguous memory allocation. Linked lists are preferred when the amount of data is not known beforehand.
Memory Organization in C
Memory is divided into Code Segment, Data Segment, Heap, and Stack. Linked list nodes are generally allocated in Heap memory.
Stack vs Heap
Stack stores local variables and is managed automatically. Heap stores dynamically allocated memory and is managed manually using malloc(), calloc(), realloc(), and free().
Dynamic Memory Allocation
malloc() allocates memory, calloc() allocates and initializes memory, realloc() resizes allocated memory, and free() releases memory.
// Both of these allow you to do:
 arr[2] = 10;
int arr1[5];                       // Array on the Stack
int *arr2 = calloc(5, sizeof(int)); // calloc on the Heap
Node Structure
struct Node
 { int data;
 struct Node *next;  //self referential structure  }; 



The data field stores information and the next pointer stores the address of the next node(which is again a pointer to the structure).

Meta Data

Think about how the free() function works.
 You only pass it a single pointer: free(arr);.
 Notice that you never have to tell free() how many bytes to delete!
How does the computer know exactly how much memory to wipe out?
Meta data is a hidden block of metadata that sits immediately before the memory address handed to you by malloc() or calloc().
When you request memory, the allocator secretly allocates a slightly larger block than what you asked for.

What does the Metadata actually contain?
While the exact structure depends entirely on your Operating System and C library implementation (like glibc), this hidden header typically contains two core pieces of information:
1.	The Size of the Block: The exact number of bytes allocated for this chunk.
2.	Management Flags / Status: Bits that tell the system whether this specific chunk of memory is currently "Free" or "In Use" (Allocated). It might also contain pointers to the next free block in the heap's internal tracking chain

 Eg int *ptr = (int *)malloc(10 * sizeof(int)); // Requesting 40 bytes
 

Corrupting the Metadata
Because this metadata sits directly in front of your buffer, it exposes a massive security and stability vulnerability known as a Heap Buffer Overflow.
If you have an array allocated via malloc and you write data before index 0 (e.g., trying to access ptr[-1]), or if an adjacent memory block overflows past its end, you will overwrite this hidden metadata.
When your program later calls free(ptr);, the system reads that corrupted metadata, gets completely confused about how much memory to release, and crashes violently with a "heap corruption detected" error or segmentation fault.

Node Creation
A node is created using malloc(). Memory is allocated in the heap and the returned address is stored in a pointer.
Memory Representation

Head -> [10|addr] -> [20|addr] -> [30|NULL]. 
Nodes may be physically scattered in memory but are logically connected through pointers.
Insertion
Insertion requires memory allocation for a new node and updating pointer links.
Deletion
Deletion requires unlinking the node and calling free() to return memory to the system.
Memory Leak
A memory leak occurs when allocated memory is not freed. This wastes RAM and can eventually crash long-running programs.
Dangling Pointer
A dangling pointer points to memory that has already been freed. Accessing it leads to undefined behavior.
Common Errors
Memory leaks, dangling pointers, double free, null pointer dereference, and uninitialized pointers.
Best Practices
Always check malloc(), always free allocated memory, set pointers to NULL after free(), and avoid unnecessary allocations.
Time Complexity
Insertion at beginning O(1), insertion at end O(n), deletion O(n), traversal O(n).
Real-World Applications
Operating systems, browser history, playlists, undo/redo systems, task scheduling, and memory allocators.
Viva Questions and Answers
Q: Why are linked lists stored in heap memory?
A: Their size changes dynamically during runtime.

Q: What is a memory leak?
A: Allocated memory that is never released.

Q: What is a dangling pointer?
A: A pointer that references freed memory.

Q: Why is free() important?
A: It prevents memory leaks by releasing unused memory.

Q: Difference between stack and heap?
A: Stack is automatic, heap is manually managed.
