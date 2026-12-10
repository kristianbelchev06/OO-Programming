# Chapter 2 · Practical Lab 3 · Evidence
## Enemy wave memory console

Name or student identifier: Kristian Belchev

Date (YYYY-MM-DD): 2026-12-10

Repository URL, if used: https://github.com/kristianbelchev06/OO-Programming

Visual Studio version: Visual Studio Community 2026

Platform Toolset: v145  Language: C++17  Configuration: Debug  Platform: x64

---

## 01 · Project setup

**Project name:**

EnemyWaveMemoryLab

**Files created:**

- [x] `Main.cpp`
- [x] `Enemy.h`
- [x] `Enemy.cpp`
- [x] `EnemyWave.h`
- [x] `EnemyWave.cpp`

**Build settings checked:**

- [ ] Platform Toolset `v145`
- [ ] C++ Language Standard `ISO C++17`
- [ ] Warning Level `/W4`
- [x] `Debug`
- [x] `x64`

**First successful output:**

```text
Enemy wave memory lab
```

**Did the empty project build and run successfully?**

The final project built and ran successfully.

If no, briefly record the problem you fixed:

No problems recorded.

---

## 02 · One dynamic Enemy

**Allocation expression used:**

```cpp
new Enemy{}
```

**Starting health predicted:**

100

**Health after 30 damage predicted:**

70

**Actual output:**

```text
Single dynamic enemy
Starting health: 100
After 30 damage: 70
```

**Who owns the dynamically allocated Enemy?**

Main owns it through pEnemy.

**Which statement releases that allocation?**

```cpp
delete pEnemy;
```

**Why does setting the pointer to nullptr not replace the required release?**

Because nullptr does not free the memory.

---

## 03 · Raw dynamic Enemy array

**Array count:**

3

**Prediction before running:**

- Enemy 0 health: 75
- Enemy 1 health: 0
- Enemy 2 health: 40
- Alive enemies: 2
- Total health: 115

**Actual output:**

```text
Raw dynamic array
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
Alive enemies: 2
Total health: 115
```

**Which cleanup form did you use?**

delete[] pEnemies;

**Why would deleting each element individually be incorrect for this array?**

Because the enemies were created together in one array.

### Objects versus pointer slots

new Enemy[3] creates three Enemy objects.

new Enemy*[3]{} creates three null pointers and creates 0 Enemy objects.

---

## 04 · EnemyWave ownership

**Accepted wave-count range:**

0 to 5.

**What happens for EnemyWave{8}?**

It creates an empty wave.

**Why is this forward declaration sufficient in EnemyWave.h?**

```cpp
class Enemy;
```

Because EnemyWave only stores an Enemy pointer.

**Why must EnemyWave.cpp include Enemy.h?**

Because it needs to create and use Enemy objects.

**Which allocation is owned by the EnemyWave destructor?**

The dynamic Enemy array.

**Which cleanup form must the destructor use?**

delete[] m_enemies;

**Why are the copy constructor and copy assignment deleted?**

To stop two objects from deleting the same memory.

---

## 05 · EnemyWave behaviour

**Prediction before running:**

- count(): 3
- healthAt(0): 75
- healthAt(1): 0
- healthAt(2): 40
- aliveCount(): 2
- totalHealth(): 115

**Actual output:**

```text
Owned wave
Enemies: 3
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
Alive enemies: 2
Total health: 115
```

### Invalid index check

```cpp
wave.damageEnemy(9, 10);
```

**Predicted return value:**

false

**Should the stored health values remain unchanged?**

Yes.

**Why must the index be checked before m_enemies[t_index] is used?**

To stop the program from accessing memory outside the array.

---

## 06 · Invalid wave

**Prediction for EnemyWave invalid{8}:**

- count: 0
- total health: 0
- dynamic Enemy array allocated? No.

**Actual output:**

```text
Invalid wave
Enemies: 0
Total health: 0
```

---

## Allocation ledger

| Allocation | What exists | Owner | Matching release |
|---|---|---|---|
| `new Enemy{}` | One Enemy | Main | `delete pEnemy` |
| `new Enemy[enemyCount]` | Three enemies | Main | `delete[] pEnemies` |
| `new Enemy[m_count]` inside EnemyWave | Enemy array | EnemyWave | `delete[] m_enemies` |

---

## Final console check

**Final program output:**

```text
Enemy wave memory lab

Single dynamic enemy
Starting health: 100
After 30 damage: 70

Raw dynamic array
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
Alive enemies: 2
Total health: 115

Owned wave
Enemies: 3
Enemy 0 health: 75
Enemy 1 health: 0
Enemy 2 health: 40
Alive enemies: 2
Total health: 115

Invalid wave
Enemies: 0
Total health: 0
```

**Does it match the published output in the practical?**

Yes.

If no, record the remaining difference:

No differences.

---

## Short understanding check

**1. What is the difference between a pointer variable and the dynamically allocated object it identifies?**

The pointer stores an address and the object stores the actual data.

**2. Why does new Enemy[3] use delete[] rather than delete?**

Because it creates an array of objects.

**3. Why does destroying an EnemyWave need to release its array?**

To free the memory and prevent memory leaks.

**4. Why does the raw pointer type alone not prove who owns the target?**

Because different pointers can point to the same object.

**5. Why is a correct printed value not enough to prove that the lifetime logic is correct?**

Because memory problems can still happen even when the output is correct.

---

## One problem I fixed

**What went wrong?**

No problems recorded.

**What did I change?**

Nothing needed fixing.

**What happened after rebuilding?**

The final program worked.

---

## Optional stretch · empty()

**Did you add bool empty() const;?**

No.

**Expected results:**

- EnemyWave{0} -> true
- EnemyWave{8} -> true
- EnemyWave{3} -> false

**Results if implemented:**

- Empty wave: true
- Invalid wave: true
- Wave with three enemies: false

---

## Final checklist

- [x] I created the Visual Studio solution and project from scratch.
- [x] All five source/header files are included in the project.
- [ ] The project builds using v145, C++17, /W4, Debug and x64.
- [x] The single dynamic Enemy is released with delete.
- [x] The raw Enemy array is released with delete[].
- [x] EnemyWave rejects counts outside 0–5 without allocating.
- [x] EnemyWave owns one dynamic Enemy array when its count is positive.
- [x] EnemyWave::~EnemyWave() releases that array using delete[].
- [x] Every array index is validated before use.
- [x] Copy construction and copy assignment remain disabled.
- [ ] Temporary boundary-check code has been removed.
- [x] The final console output matches the practical.
- [x] The final project builds successfully.

---

## Final note

One ownership or lifetime rule I can now explain without copying the workbook:

Every object created with new must be released with delete, and every array created with new[] must be released with delete[].
