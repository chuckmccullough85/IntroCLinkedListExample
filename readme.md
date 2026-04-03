# Linked List + Bubble Sort (Intro to C)

This project demonstrates how to build and use a simple linked list in C.
It also shows how to sort list contents with bubble sort using a comparator function.

## Learning Goals

By working through this example, you should practice:

- Using `struct` to model list nodes and a list container
- Managing dynamic memory with `malloc` and `free`
- Using opaque pointer types to hide implementation details
- Traversing a linked list with iterators
- Sorting data with a callback comparator
- Thinking about ownership and lifetime of pointers

## Project Files

- `llist.h`: Public interface for the list ADT
- `llist.c`: Linked list implementation
- `stringList.c`: Example program that stores and sorts names
- `.vscode/launch.json`: VS Code run/debug launch configurations
- `.vscode/tasks.json`: VS Code build/clean tasks used by launch configs
- `test`: Compiled executable (if already built)

## What the List Supports

The list stores `void*` payload pointers, so it can hold many data types.

Main API functions:

- `ll_create()`: Create an empty list
- `ll_add(list, data)`: Append an item to the end
- `ll_begin(list)`: Get iterator to first node
- `ll_next(it)`: Move iterator to next node
- `ll_get(it)`: Read payload pointer at current iterator
- `ll_sort(list, cmp)`: Bubble-sort payload pointers using comparator callback
- `ll_destroy(list)`: Free list nodes and list container

## Bubble Sort Notes

`ll_sort` uses bubble sort for clarity.

- It repeatedly scans adjacent nodes
- If two adjacent items are out of order, it swaps their payload pointers
- It stops when a full pass makes no swaps

Complexity:

- Time: $O(n^2)$ in the worst and average case
- Extra space: $O(1)$

Bubble sort is not the fastest algorithm, but it is a good teaching tool because the logic is easy to follow.

## Build and Run

From this directory, you can build with `make`:

```bash
make
```

Run with:

```bash
make run
```

Clean build artifacts with:

```bash
make clean
```

Or compile directly with `gcc`:

```bash
gcc -Wall -Wextra -pedantic -std=c11 llist.c stringList.c -o list_demo
```

## Run and Debug in VS Code

This project includes launch configurations for both running and debugging:

- `Debug list_demo (gdb)`
- `Run list_demo (no debug)`

Each launch config runs the `Build list_demo` task first (`make`) so the executable is up to date.

Open **Run and Debug** in VS Code, then choose one of the launch profiles above.

Launch configuration (`.vscode/launch.json`):

```json
{
	"version": "0.2.0",
	"configurations": [
		{
			"name": "Debug list_demo (gdb)",
			"type": "cppdbg",
			"request": "launch",
			"program": "${workspaceFolder}/list_demo",
			"cwd": "${workspaceFolder}",
			"MIMode": "gdb",
			"miDebuggerPath": "/usr/bin/gdb",
			"preLaunchTask": "Build list_demo"
		},
		{
			"name": "Run list_demo (no debug)",
			"type": "cppdbg",
			"request": "launch",
			"program": "${workspaceFolder}/list_demo",
			"cwd": "${workspaceFolder}",
			"MIMode": "gdb",
			"miDebuggerPath": "/usr/bin/gdb",
			"noDebug": true,
			"preLaunchTask": "Build list_demo"
		}
	]
}
```

Run:

```bash
./list_demo
```

Expected output (names in sorted order):

```text
Name: Alice
Name: Bob
Name: Charlie
Name: Diana
Name: Eve
Name: Frank
```

## Ownership and Memory

Important: this list does **not** free the payload data.

- `ll_destroy` only frees list nodes and the list structure
- The caller is responsible for payload memory when payloads are dynamically allocated
- In `stringList.c`, string literals are used, so no payload free is needed

## Suggested Student Exercises

1. Add `ll_size()` to return number of elements.
2. Add `ll_prepend()` to insert at the front.
3. Store dynamically allocated strings and free them correctly.
4. Modify the comparator to sort in reverse order.
5. Compare runtime behavior with larger lists.
