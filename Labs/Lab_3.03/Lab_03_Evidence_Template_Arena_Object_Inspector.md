# Chapter 03 – Practical Lab 03 – Evidence
## Arena Object Inspector

**Student ID:** Kristian Belchev
**Date (YYYY-MM-DD):** 2026-12-10
**Visual Studio version:** Visual Studio Community 2026
**Repository link:** https://github.com/kristianbelchev06/OO-Programming

Build settings: v145 · C++17 · /W4 · /GR · /EHsc · Debug · x64

---

## 01 · Project setup

- [x] Created an Empty Project named ArenaObjectInspectorLab.
- [x] Added Main.cpp, ArenaObjects.h, ArenaObjects.cpp, Inspector.h and Inspector.cpp.
- [ ] Selected C++17, /W4, /GR, /EHsc, Debug and x64.
- [x] The final project built and ran successfully.

**If a build problem occurred, what did you fix?**

No problems recorded.

---

## 02 · Shared virtual behaviour

**Which class is abstract, and why?**

ArenaObject because it has a pure virtual function.

**What does EliteGuard inherit from Guard?**

It inherits its health and member functions.

**Expected shared behaviour output:**

```text
Shared behaviour
Guard health: 60
Elite guard health: 90, bonus: 15
Supply crate items: 4
```

**Why can selected->report() call the correct function for all three objects?**

Because report() is a virtual function.

---

## 03 · Checked Guard views

| Argument | My prediction | Actual |
|---|---|---|
| &guard | 60 | 60 |
| &elite | 90 | 90 |
| &crate | -1 | -1 |
| nullptr | -1 | -1 |

**Why must the cast result be checked before calling health()?**

Because the cast can return nullptr.

**Does a successful cast create a new Guard object or owner?**

No. It only gives access to the existing object.

---

## 04 · Exact types

**Record the five exact-type checks shown in the lab:**

```text
Exact type checks
Guard is exact Guard: true
Elite is exact Guard: false
Elite is exact EliteGuard: true
Crate is exact Guard: false
Pointer is ArenaObject const*: true
```

**Why is EliteGuard Guard-compatible but not exactly Guard?**

Because EliteGuard inherits from Guard but is a different class.

**How do typeid(selected) and typeid(*selected) differ?**

The first checks the pointer type and the second checks the actual object type.

---

## 05 · Checked references

**Record the two reference-cast results:**

```text
Reference casts
Guard reference: 60
Crate reference: not a Guard
```

**What does a failed checked Guard const& conversion do, and which exception is caught?**

It throws a std::bad_cast exception.

---

## 06 · Mixed selection

**Predictions:**

- Guard-compatible objects: 2
- Exact Guard objects: 1
- Empty selection result: 0
- Positive count with null array result: -1

**Actual output:**

```text
Selection
Guard-compatible: 2
Exact guards: 1
Empty selection: 0
Missing storage: -1
```

**Which checks run before indexing the selection array?**

It checks the count and if the array is nullptr.

**Why is a null-element guard required before typeid(*slot)?**

Because a null pointer does not point to a valid object.

---

## 07 · Virtual function definition investigation

**Was the temporary error during compilation or linking?**

The expected error is during linking.

**What definition was missing?**

The body of a declared virtual function.

**What needs to be restored to fix the build?**

The missing function definition in the CPP file.

---

## 08 · Final console output

```text
Arena object inspector

Shared behaviour
Guard health: 60
Elite guard health: 90, bonus: 15
Supply crate items: 4

Checked guard views
Guard: 60
Elite guard: 90
Crate: -1
None: -1

Exact type checks
Guard is exact Guard: true
Elite is exact Guard: false
Elite is exact EliteGuard: true
Crate is exact Guard: false
Pointer is ArenaObject const*: true

Reference casts
Guard reference: 60
Crate reference: not a Guard

Selection
Guard-compatible: 2
Exact guards: 1
Empty selection: 0
Missing storage: -1
```

- [x] The visible output matches the practical's final expected result.
- [x] The final code contains the required function definitions.
- [x] The final Debug/x64 project builds successfully.

**One key difference between a compatible derived view and exact runtime type:**

A compatible view can include derived classes. An exact type check only matches the actual class.

---

## Optional stretch · Object size

Object sizes depend on the compiler and build settings. They do not prove the size of a vtable or where members are stored.

---

## Final checklist

- [x] The class definitions and member-function bodies are present.
- [x] I used dynamic_cast with safe failure handling.
- [x] I compared exact runtime types using typeid, not class-name strings.
- [x] I handled a failed reference cast using std::bad_cast.
- [x] I validated the selection count and skipped null slots.
- [ ] I performed and documented the missing virtual function definition experiment.
- [x] The final program builds and produces the expected visible output.