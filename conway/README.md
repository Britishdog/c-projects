# Conway's Game of Life

A terminal implementation of Conway's Game of Life using bit-packing and a toroidal grid implementation.

## Why Conway's Game of Life
This was my first personal project right after finishing my second semester in university where I had my first experience with C, a rather rough one, but I ended up liking it. I researched what I could do to summarize the entire semester and to test some things I learnt myself about the language, and Conway's Game of Life came up.

## How it works
- Each cell holds two values, the high nibble belongs to the state(alive or dead) and the low one the alive neighbor count. 
- There are two matrices, one that gets processed for changes and a snapshot of that one so changes don't affect while updating the other cells.
- Instead of one printf per cell, drawSim builds the whole frame in a single string and draw prints it with one printf, avoiding the overhead.
- main() prompts you to choose dimensions and lets you dynamically see the changes and fast-forward 100 generations.

## Build and run
This is the setup I used, I tested with clang, haven't tried with gcc 
`clang -Wall -Wextra -std=c99 Conway-Game-of-Life.c -o <output>`
A terminal that supports ANSI escape sequences is required for it to display correctly!

## Known issues
- generatePopulation logic is done under an assumption I had about how the rand() function worked, because I hadn't read the function parameters or return type.
- Using dimensions that do not fit in your terminal will cause it to break the display, the game will still work, but the cursor doesn't scroll back correctly because of how ANSI characters handle it.

## Planned fixes
- Correcting generatePopulation with a correct set-up and changing how the "quota" is handled.

## Note
About bugs: There are probably more bugs than the two mentioned, I'll be discovering them as I progress with C and fixing them when I have the time to.
About AI usage: I used AI to improve the code readability(like using guide for drawSim) and to help me catch a bug when making the drawSim function regarding the escape sequence set up and the toroidal implementation. The entire rest of the code was designed, written and tested by me.