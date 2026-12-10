# Chapter 2 · Practical Lab 1 · Evidence
## Training bot status console

Name or student identifier: Kristian Belchev

Date (YYYY-MM-DD): 2026-12-10

Repository URL, if used: https://github.com/kristianbelchev06/OO-Programming

Visual Studio version: Visual Studio Community 2026

Platform Toolset: v145 Language: C++17 Configuration: Debug Platform: x64

---

## 01 · Project setup

**Project name:**

TrainingBotLab

**Files currently in the project:**

- [x] `Main.cpp`
- [x] `TrainingBot.h`
- [x] `TrainingBot.cpp`

**Build settings checked:**

- [ ] Platform Toolset `v145`
- [ ] C++ Language Standard `ISO C++17`
- [ ] Warning Level `/W4`
- [x] `Debug`
- [x] `x64`

**First successful console output:**

```text
Training bot lab
```

**Did the starter project build and run successfully?**

Yes.

If no, briefly record the problem you fixed:

No problems.

---

## 02 · First class and first object

**Expected health before running:**

100

**Actual console output:**

```text
Starting health: 100
```

**Complete this sentence:**

TrainingBot is the class, while bot is an object created from it.

**Why is m_health private?**

So it cannot be changed directly from outside the class.

**Status:**

Complete.

---

## 03 · Challenge 1 — damage

### Normal damage

**My prediction before running:**

Health will be: 75

**Actual health:**

75

### Large damage

**My prediction before running:**

Health will be: 0

**Actual health:**

0 in the final heavy damage test.

**Why should the result be 0 rather than a negative number?**

Because health cannot go below 0.

**Status:**

Final damage check complete.

---

## 04 · Challenge 2 — isAlive()

### After 25 damage

**Expected result:**

```text
Alive: true
```

**Actual result:**

```text
Alive: true
```

### After heavy damage

**Expected result:**

```text
Alive now: false
```

**Actual result:**

```text
Second bot alive: false
```

**Why is isAlive() declared with const?**

Because it does not change the health.

**Status:**

Complete.

---

## 05 · Constructors

**Starting health of firstBot:**

100

**Starting health of secondBot:**

40

**What does this part of the constructor do?**

```cpp
: m_health{t_health}
```

It sets the starting health.

**Status:**

Complete.

---

## 06 · Challenge 3 — two separate objects

### First run

**My prediction before running:**

- firstBot health: 75
- secondBot health: 30

**Actual values:**

- firstBot health: 75
- secondBot health: 30

### Small prediction check

**Prediction:**

- firstBot health: 75
- secondBot health: 0

**Values to confirm:**

- firstBot health: 75
- secondBot health: 0

**What does this experiment show about two objects created from the same class?**

Each bot has its own health.

**Status:**

Separate health values confirmed.

---

## 07 · Final program check

**Paste your final console output below:**

```text
Training bot lab

First bot
Starting health: 100
After 25 damage: 75
Alive: true

Second bot
Starting health: 40
After 10 damage: 30
Alive: true

Heavy damage
Second bot health: 0
Second bot alive: false
```

**Does your output match the lab?**

Yes.

If no, briefly describe the remaining difference:

No differences.

---

## Short understanding check

**1. What is the difference between TrainingBot and firstBot?**

TrainingBot is a class and firstBot is an object.

**2. Why is m_health private?**

To protect the health from direct changes.

**3. Why are health() and isAlive() const member functions?**

Because they do not change the object.

**4. What does the member initialiser list in TrainingBot(int t_health) do?**

It sets the starting health.

---

## One problem I fixed

**What went wrong?**

No problems.

**What did I change?**

Nothing needed fixing.

**What happened after rebuilding?**

The program worked.

---

## Optional stretch · reset()

**Did you add reset()?**

No.

**Expected output after reset:**

```text
After reset: 100
```

**Output if implemented:**

```text
After reset: 100
```

**What does reset() change?**

It sets the health back to 100.

---

## Final checklist

- [x] I created the solution and project from scratch.
- [x] Main.cpp, TrainingBot.h and TrainingBot.cpp are in the project.
- [ ] The project builds using C++17, /W4, Debug and x64.
- [x] m_health is private.
- [x] takeDamage() does not allow health to become negative.
- [x] health() is const.
- [x] isAlive() is const.
- [x] The default constructor starts a bot at 100 health.
- [x] TrainingBot(int) creates a bot with the supplied starting health.
- [x] Two TrainingBot objects keep separate health values.
- [x] My final console output matches the published output.
- [ ] Any temporary changes used for prediction checks have been restored.
- [x] The final project builds successfully.

---

## Final note

One class concept I can now explain without copying the lab:

A class is used to create objects. Each object has its own values.