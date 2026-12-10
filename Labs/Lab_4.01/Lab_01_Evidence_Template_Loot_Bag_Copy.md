# Chapters 4–5 · Practical Lab 01 · Evidence
## Loot bag copy console

Student identifier: Kristian Belchev

Date (YYYY-MM-DD): 2026-12-10

Visual Studio version: Visual Studio Community 2026

Repository link: https://github.com/kristianbelchev06/OO-Programming

Build: v145 · C++17 · /W4 · /EHsc · Debug · x64

---

## 01 · Project created from scratch

- [x] Main.cpp is included in the project.
- [x] LootBag.h is included in the project.
- [x] LootBag.cpp is included in the project.
- [x] The project builds successfully.
- [ ] I checked the required v145/C++17/Debug/x64 settings.

If the first build failed, what did you fix?

No problems recorded.

---

## 02 · One owning bag

Starting values:

- Slot count: 3
- Slot 0: 10
- Slot 2: 30
- Slot 1 after setSlot(1, 45): 45

Expected Basic bag output:

```text
Basic bag
Count: 3
First: 10
Last: 30
Middle changed: true
Middle: 45
```

Why does the destructor use delete[] instead of delete?

Because it deletes an array.

What does data() return, and who releases that storage?

It returns a pointer to the array. LootBag releases the memory.

---

## 03 · Shallow-copy thought experiment

- After the hypothetical assignment, what array does left point to? Y.
- What array does right point to? Y.
- What happened to X? Its address was lost, causing a memory leak.
- Why could destruction later be unsafe? Both objects could delete the same array.

Why is a borrowed pointer different from a second owner?

A borrowed pointer uses the memory but does not delete it.

---

## 04 · Deep-copy assignment

Prediction:

- Source slot 0: 77
- Target slot 0: 9
- Do the two data() pointers differ? Yes.

Deep assignment output:

```text
Deep assignment
Source: 77
Target: 9
Independent storage: true
```

Complete the four stages:

1. Check: Check for self-assignment.
2. Prepare: Create a new array.
3. Copy: Copy the values into the new array.
4. Commit: Delete the old array and use the new one.

Why is the old destination allocation kept alive during preparation?

So the old data is not lost if the new allocation fails.

---

## 05 · Self-assignment

- Predicted target slot 0: 9
- Actual target slot 0: 9

What are the expressions used to identify self-assignment?

this == &t_other

---

## 06 · Copy construction

In LootBag copied = source;, is the destination being created or assigned to?

Created.

Predicted values:

- Original: 20
- Copy: 5
- Independent storage check: true

Actual output:

```text
Copy construction
Source middle: 20
Copy middle: 5
Independent storage: true
```

Why does the copy constructor not release an old destination array?

Because the object is new and has no old array.

---

## 07 · Chaining and a copied function parameter

For a = b = c;, which assignment is evaluated first?

b = c.

After c's first slot has been set to 88:

- a slot 0: 88
- b slot 0: 88
- c slot 0: 88
- All three independent: true

For previewFirst(LootBag t_bag):

- The returned preview value is: 99
- The caller's unchanged original value is: 7

Why do the values differ?

Because the function changes a copy, not the original.

---

## 08 · Final console output

```text
Loot bag copy lab

Basic bag
Count: 3
First: 10
Last: 30
Middle changed: true
Middle: 45

Deep assignment
Source: 77
Target: 9
Independent storage: true

Self-assignment
Target still: 9

Copy construction
Source middle: 20
Copy middle: 5
Independent storage: true

Chained assignment
A first: 88
B first: 88
C first: 88
All independent: true

Empty bag
Count: 0
No allocation: true

By-value preview
Preview: 99
Original: 7
```

Does your output match the published lab transcript?

Yes, all visible results match.

If no, record what still differs:

No visible differences.

---

## Short understanding check

**1. Why does copying an owning raw pointer's address not count as a deep copy?**

Because both pointers would point to the same memory.

**2. What distinguishes a copy constructor from a copy assignment operator?**

A copy constructor creates a new object. Assignment changes an existing object.

**3. What does return *this; return in the assignment function?**

It returns a reference to the current object.

**4. Why might a std::vector<int> remove the need for a handwritten destructor and copy operations in a new class?**

Because vector manages its own memory and copying.

---

## One problem I fixed

What went wrong?

No problems recorded.

What did you change?

Nothing needed fixing.

What happened after rebuilding?

The final program worked.

---

## Optional stretch — resize()

Expected behaviour:

- Growing from 2 to 4 creates two extra slots.
- Shrinking to 1 keeps the first slot.
- A length of 6 is rejected because the maximum is 5.

---

## Final checklist

- [x] The project was created from scratch with the expected three C++ files.
- [x] I can explain the owner and the borrowed data() pointer.
- [ ] Copying was disabled until the safe functions were in place.
- [x] The destructor uses delete[].
- [x] Assignment handles self-assignment and prepares before committing.
- [x] The copy constructor allocates independent storage for a non-empty source.
- [x] I can distinguish copy construction, assignment and a by-value parameter.
- [x] Chained assignment works.
- [x] The empty bag has zero slots and no allocation.
- [x] My visible final console output matches the published output.
- [x] The final project builds successfully.

One ownership rule I can now explain without copying the brief:

Each owning object should have its own memory and delete it when it is destroyed.