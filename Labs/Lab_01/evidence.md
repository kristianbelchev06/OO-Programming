# Practical Lab 1 — evidence

Repository URL:https://github.com/kristianbelchev06/OO-Programming
Final commit identifier: submit separately if adding it here would create a new commit.
Build configuration: Debug, x64, C++17, /W4, MSVC v143.
Known unfinished requirements: Test verification and submission.

## A — Structure and diagnosis

| Fault | First useful diagnostic | Stage and cause | Repair | Verified result |
| --- | --- | --- | --- | --- |
| 1 | C2143 | Compiler: missing semicolon | Added the semicolon | Works |
| 2 | Unresolved function (expected error) | Linker: wrong function name | Changed display to show | Works |

Build explanation (maximum 80 words):

I used C++17 and MSVC in Visual Studio. Dispatch.h declares the function and Dispatch.cpp defines it. Main.cpp calls the function. Build updates changed files and Rebuild builds everything again.

## B — Input recovery

Explain the different jobs of state reset and input removal (two sentences):

clear() resets the input errors.
ignore() removes the unwanted input.

## D — Pointer trace

Use observed address values or symbolic labels that identify the same objects consistently.

A = availableStock address
B = dispatchCount address
C = selectedQuantity address

Expected pointer trace:

| State | totalStock | availableStock | dispatchCount | Selected object | Stored pointer value | Pointer's own address | Dereferenced value, if valid |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Before stock update | 40 | 40 | 0 | availableStock | A | C | 40 |
| After stock update | 40 | 15 | 0 | availableStock | A | C | 15 |
| After retargeting/increment | 40 | 15 | 1 | dispatchCount | B | C | 1 |
| After null reset | 40 | 15 | 1 | None | nullptr | C | Not evaluated |

Explain selectedQuantity, *selectedQuantity and &selectedQuantity:

selectedQuantity stores the address.
*selectedQuantity gets the value.
&selectedQuantity gets the pointer's own address.

Explain ownership and why non-null is not a universal safety guarantee:

The pointer uses existing variables, so delete is not needed. A pointer can still have an invalid address even if it is not null.

## E — Tests

Record predictions before running. Do not claim a test passed unless you ran it.

| ID | Input/data | Expected | Actual/exit status | Pass/fail | Interpretation |
| --- | --- | --- | --- | --- | --- |
| P1 | Baseline, 25 | Dispatched 25, remaining 15, count 1 | Correct, 0 | Pass | Normal request works |
| P2 | 4 6, request 25 | Dispatched 10, remaining 0, count 1 | Pending | Pending | Low stock |
| P3 | Baseline, 0 | Dispatched 0, remaining 40, count 0 | Pending | Pending | Zero request |
| P4 | abc, 80, 25abc | Reject twice and accept 25 | Input recovery confirmed | Pass | Invalid input works |
| P5 | Missing file | Open error, exit 1 | Pending | Pending | Missing file |
| P6 | Empty file | No entries error, exit 1 | Pending | Pending | Empty file |
| P7 | 12 8 + | Invalid data error, exit 1 | Pending | Pending | Invalid data |
| P8 | own case | 0 0, request 25 | Dispatched 0, remaining 0, count 0 | Pending | Pending | Zero stock |

Why does the extra test detect something the baseline does not?

It checks that zero stock is valid and does not count as an empty file.

Final baseline restored: Yes.

Both projects build / recorded limitations: Both projects build and run. Some tests and the pointer trace still need verification.

Source snapshot and evidence submitted: Not yet.