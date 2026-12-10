# Chapter 2 · Practical Lab 2 · Evidence
## Beacon pool console

Name or student identifier: Kristian Belchev

Date (YYYY-MM-DD): 2026-12-10

Repository URL, if used: https://github.com/kristianbelchev06/OO-Programming

Visual Studio version: Visual Studio Community 2026

Platform Toolset: v145 Language: C++17 Configuration: Debug Platform: x64

---

## 01 · Project setup

**Project name:**

BeaconPoolLab

**Files created:**

- [x] `Main.cpp`
- [x] `Beacon.h`
- [x] `Beacon.cpp`
- [x] `Receiver.h`
- [x] `Receiver.cpp`
- [x] `BeaconPool.h`
- [x] `BeaconPool.cpp`

**Build settings checked:**

- [ ] Platform Toolset `v145`
- [ ] C++ Language Standard `ISO C++17`
- [ ] Warning Level `/W4`
- [x] `Debug`
- [x] `x64`

**First successful console output:**

```text
Beacon pool lab
```

**Did the starter project build and run successfully?**

Yes.

If no, briefly record the problem you fixed:

No problems.

---

## 02 · Receiver and Beacon

**Why is this enough in Receiver.h?**

```cpp
class Beacon;
```

Because Receiver only uses a reference to Beacon.

**Which files did you include in Receiver.cpp before calling t_beacon.x()?**

Receiver.h and Beacon.h.

**Prediction before running:**

A receiver at 35 and a beacon at 10 should have range: 25

**Actual output:**

```text
Connection check
Range to beacon: 25
```

**Status:**

Complete.

---

## 03 · BeaconPool composition

**Why does BeaconPool.h need the complete Beacon definition rather than only a forward declaration?**

Because it stores Beacon objects in an array and needs to know their size.

**What does this declaration permit?**

```cpp
friend class BeaconPool;
```

It allows BeaconPool to access private members of Beacon.

**Does friendship itself make BeaconPool own a Beacon?**

No. The array is what makes it own the Beacon objects.

**Status:**

Complete.

---

## 04 · Request logic

### Published sequence

**My prediction before running:**

- request 30 -> slot 0
- request 60 -> slot 1
- request 90 -> slot 2
- request 50 when full -> slot -1

**Actual values:**

- request 30 -> slot 0
- request 60 -> slot 1
- request 90 -> slot 2
- request 50 when full -> slot -1

**What range of signal strengths does your request() accept?**

1 to 100.

**When should s_successfulRequests increase?**

When a request is successful.

**Status:**

Complete.

---

## 05 · Release and reuse

**Prediction before running:**

- released slot: 1
- released result: true
- strength after release: 0
- reused slot: 1

**Actual result:**

```text
Release and reuse
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4
```

**Why does reset() clear the strength as well as the active flag?**

So the beacon does not keep its old strength.

**Why must release() validate the index before accessing the array?**

To stop it from accessing an invalid slot.

**Status:**

Complete.

---

## 06 · Per-object state and shared state

**Pool B starts with active count:**

0

**Its first successful request should use slot:**

0

**Should using Pool B change Pool A's active count?**

No.

**Expected shared successful-request tally after the Pool B request:**

5

**Actual output:**

```text
Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

Complete the statements:

m_beacons is per-object state because each BeaconPool object has its own array.

s_successfulRequests is shared state because every BeaconPool object refers to the same tally.

---

## 07 · Boundary check

**Prediction:**

- returned slot: -1
- active count afterwards: 0
- should the shared tally increase? No.

**Expected result to confirm:**

The request returns -1, the active count stays at 0 and the shared tally does not increase.

---

## Final console check

**Paste your final console output below:**

```text
Beacon pool lab

Connection check
Range to beacon: 25

Pool A
Start active: 0
Request 30 -> slot 0
Request 60 -> slot 1
Request 90 -> slot 2
Request 50 -> slot -1
Active beacons: 3
Successful requests: 3

Release and reuse
Released slot 1: true
Strength after release: 0
Request 75 -> slot 1
Active beacons: 3
Successful requests: 4

Pool B
Pool B active: 0
Pool B request 25 -> slot 0
Pool A active: 3
Pool B active: 1
Successful requests: 5
```

**Does it match?**

Yes.

If no, record the remaining difference:

No differences.

---

## Short understanding check

**1. Why can Receiver.h forward-declare Beacon?**

Because it only uses a reference to Beacon.

**2. Why can BeaconPool.h not use only the same forward declaration for its array?**

Because it needs to know the size of the Beacon objects.

**3. What does friend class BeaconPool; grant, and what does it not grant?**

It gives access to private members but does not give ownership.

**4. Why are poolA and poolB independent even though they use the same class?**

Because each pool has its own array of beacons.

**5. Why can successfulRequests() be called using BeaconPool::successfulRequests()?**

Because it is a static function.

---

## One problem I fixed

**What went wrong?**

No problems.

**What did I change?**

Nothing needed fixing.

**What happened after rebuilding?**

The program worked.

---

## Optional stretch · full()

**Did you add bool full() const;?**

No.

**Expected results:**

- new pool: false
- after three successful requests: true
- after one release: false

**Results if implemented:**

- new pool: false
- full pool: true
- after release: false

---

## Final checklist

- [x] I created the solution and project from scratch.
- [x] All seven source/header files are included in the project.
- [ ] The project builds with v145, C++17, /W4, Debug and x64.
- [x] Receiver.h uses a forward declaration of Beacon.
- [x] Receiver.cpp includes the complete Beacon definition before calling Beacon members.
- [x] BeaconPool.h includes Beacon.h because it stores Beacon objects by value.
- [x] request() validates strength, uses the first free slot and returns -1 when it cannot serve a request.
- [x] release() validates the index and resets released state.
- [x] activeCount() reports the state of one pool only.
- [x] successfulRequests() reports the shared class-wide tally.
- [x] My final console output matches the practical.
- [ ] Temporary boundary-check edits have been restored.
- [x] The final project builds successfully.

---

## Final note

One class-relationship concept I can now explain without copying the workbook:

Each object has its own variables, but static variables are shared between all objects.