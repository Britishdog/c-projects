# Stack allocator

A pool allocator based on a fixed size array.

## Why "stack" allocator
This began as an array inside main() which is from where the name stack came from, as it would be in the stack, but I chose to move it to a global array and make it static as a way to also learn a bit more things, so technically it should be .bss allocator!

## How it works
- Two arrays manage everything. One array is where the actual data lives, the other is for bookkeeping, heap[] and heapBlock[] respectively
- pool_alloc finds the first space that is big enough to house the requested bytes, then it reserves the space and hands you back the pointer
- pool_free gets a pointer, finds out where in the array the pointer you asked to free was, and clears from heapBlock[], if it was an invalid allocation or you already freed that pointer it's undefined.
- main() automatically populates randomly the array, once it's done it will print the state of the heap[] and heapBlock[] and ask you whether to free one specific element, attempt a null pointer or quit.

## Build and run
This is the setup I used, I tested with clang, haven't tried with gcc 
`clang -Wall -Wextra -std=c99 stack-allocator.c -o <output>`

## Known issues
- Returned pointers are not aligned for their type
- In main() when the arrays are populated at random I used an assumption of how the random functions worked, because I didn't read the function declaration nor return type
- Freeing a pointer already freed is not defined and can break
- Using two bytes of metadata per one of data. Read note
- updateFirst could be simplified along pool_alloc search and done in the same pass

## Planned fixes
- Correcting the random set up of heap[] and heapBlock[] inside main()
- Fix pointer alignment.

## Note
About updates: This was an exercise to learn pointers and a bit about memory, so other than fixing actual bugs I won't be rewritting architectural choices(like the uint16_t array to keep track of the uint8_t array, which would be 2 bytes of metadata per one byte of data)
About AI usage: I used AI to improve the code readability once again, and for one issue with updateFirst, where I had put it in the wrong order so it practically did nothing.