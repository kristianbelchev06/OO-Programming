# Chapter 3 · Practical Lab 1 · Evidence
## Combat unit inheritance console

Name or student identifier: Kristian Belchev

Date (YYYY-MM-DD): 2026-12-10

Repository URL, if used: https://github.com/kristianbelchev06/OO-Programming

Visual Studio version: Visual Studio Community 2026

Platform Toolset: v145 · Language: C++17 · Build: Debug / x64 · Warning level: /W4

---

## 01 · Project created from scratch

**Project and solution name:**

CombatUnitInheritanceLab

Files present:

- [x] `Main.cpp`
- [x] `CombatUnit.h`
- [x] `CombatUnit.cpp`
- [x] `Archer.h`
- [x] `Archer.cpp`

- [ ] I selected v145, ISO C++17, /W4, and Debug/x64.
- [x] The final program built successfully.

**If the first build needed a repair, what did you fix?**

No repair recorded.

---

## 02 · CombatUnit base

**What health did you give the first CombatUnit?**

60

**What did attackPower() return?**

Expected: 0

**Predict before running: what should happen when the inner block ends?**

The destructor should run.

**Expected console output:**

```text
Base unit
+ CombatUnit
Health: 60
Attack: 0
- CombatUnit
```

**Why is m_health private rather than directly editable from main()?**

To stop health from being changed directly.

---

## 03 · Archer inheritance

**Predict before running:**

```text
+ CombatUnit
+ Archer
- Archer
- CombatUnit
```

**Constructor/destructor order:**

```text
+ CombatUnit
+ Archer
- Archer
- CombatUnit
```

**Starting health:**

80

**Archer attack power:**

12

**Why must the Archer constructor initialise CombatUnit{t_health} before its own body runs?**

Because the base class must be created first.

**Can Archer directly access CombatUnit's private m_health? Why?**

No, because it is private.

---

## 04 · Copy or view?

| Expression | Prediction | Observed |
|---|---|---|
| `archer.attackPower()` | 12 | 12 |
| `baseCopy.attackPower()` | 0 | 0 |
| `baseView.attackPower()` | 0 | 0 |
| `pBase->attackPower()` | 0 | 0 |
| `archer.attackPower()` again | 12 | 12 |

**Which declaration makes a new independent base object?**

```cpp
CombatUnit baseCopy{archer};
```

**Which declarations are only views of the original Archer?**

```cpp
CombatUnit const& baseView{archer};
CombatUnit const* pBase{&archer};
```

**Why does a base reference produce the base attack result even though it still refers to the Archer?**

Because attackPower() is not virtual.

**Why does the copied CombatUnit produce a destructor message without printing another parameterised constructor message?**

Because it uses the copy constructor.

---

## 05 · Known-object conversion

**Identify the complete object that pUnit points into:**

Archer.

**Expected base health:**

75

**Expected recovered Archer attack:**

9

**Observed values:**

Base health: 75
Recovered attack: 9

**What fact makes this particular static_cast<Archer*> valid?**

The original object is an Archer.

**Should either pointer be deleted in this lab? Explain briefly.**

No, because the object was not created with new.

---

## 06 · Access investigation

**Before changing the inheritance keyword, predict which access rule will change.**

Public base members become protected in Archer.

**Did you temporarily try protected inheritance?**

No.

**Expected compiler result:**

Main cannot access inherited public members or freely convert Archer to CombatUnit.

- [x] The class uses public CombatUnit inheritance.
- [x] The project builds successfully.

---

## Final console check

- [ ] All four sections match the expected output published in the lab.
- [x] The program reports attack 12 directly, and 0 through the copied/base views.
- [x] A known-object cast reports base health 75 and recovered attack 9.
- [x] The visible constructor/destructor messages appear in the expected order.
- [x] The final project builds successfully.

**Remaining difference from the published output, if any:**

No visible differences.

---

## One problem I fixed

**What happened?**

No issue recorded.

**What did I change?**

Nothing needed fixing.

**What happened after rebuilding?**

The program worked.

---

## Optional stretch · VeteranArcher

**Attempted?**

No.

**Predicted attack for arrow power 12 and bonus 3:**

15

**Expected result:**



**Why would you write Archer::attackPower() inside the third-level function?**



---

## Final reflection

Inheritance lets a class use another class's features. Slicing copies only the base part, while a reference or pointer still refers to the original object.
