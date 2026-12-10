# Chapter 03 · Practical Lab 02 · Evidence
## Game ability virtual console

Student identifier: Kristian Belchev

Date (YYYY-MM-DD): 2026-12-10

Visual Studio version: Visual Studio Community 2026

Platform Toolset: v145 · ISO C++17 · /W4 · Debug / x64

Repository URL: https://github.com/kristianbelchev06/OO-Programming

---

## 01 · Project setup

Project name: GameAbilityVirtualLab

- [x] `Main.cpp`
- [x] `Abilities.h`
- [x] `Abilities.cpp`
- [x] `Runner.h`
- [x] `Runner.cpp`

- [ ] v145 selected
- [ ] ISO C++17 selected
- [ ] `/W4` selected
- [x] Debug / x64 selected
- [x] The program built and printed `Game ability lab`

One project problem I solved, if applicable:

None.

---

## 02 · Non-virtual calls

My prediction for the three calls:

- Direct ShieldAbility: Shield power: 20
- GameAbility base reference: GameAbility activate
- Direct HealAbility: Healing points: 15

Expected non-virtual output:

```text
Direct: Shield power: 20
Base view: GameAbility activate
Second type: Healing points: 15
```

Why does the base reference use that function body?

Because the function is not virtual and the reference uses the base class.

---

## 03 · Virtual calls and override

Expected base-reference result:

Shield power: 20

Actual base-reference result:

Shield power: 20

Which part of this declaration must match the base to make the override valid?

The function name, parameters, return type and const must match.

Const mismatch explanation:

The compiler rejects it because the functions do not match.

- [x] The final declaration matches the base.

---

## 04 · Abstract GameAbility

What is the purpose of the following declaration?

```cpp
virtual void activate() const = 0;
```

It makes the class abstract and makes derived classes implement activate() to become concrete.

Which of the following may be a complete object?

- GameAbility generic{10}; — Rejected because GameAbility is abstract.
- ShieldAbility shield{20}; — Allowed because it implements activate().

- [x] The final code contains no invalid abstract objects.
- [x] The remaining valid program builds.

---

## 05 · Virtual destructor and ownership

Expected destructor messages:

```text
- HealAbility
- GameAbility
```

Observed two-line destructor trace:

```text
- HealAbility
- GameAbility
```

Why does the base destructor need to be virtual for this deletion?

So both destructors are called correctly.

Why should you not delete a pointer that merely refers to a local ShieldAbility?

Because the local object was not created with new.

---

## 06 · Generic runner

Predicted number of activations: 2

Actual number: 2

Were shield and heal's stored powers unchanged?

Yes.

Boundary calls:

| Call | Predicted | Actual |
|---|---|---|
| activateReady(nullptr, 0) | 0 | 0 |
| activateReady(nullptr, 1) | -1 | -1 |

Why must the runner check a slot for nullptr before calling power() or activate()?

To avoid accessing an invalid pointer.

Why can a third concrete ability join the array without a new branch in Runner.cpp?

Because the runner uses virtual functions from GameAbility.

---

## Final output

```text
Game ability lab

Virtual calls
Direct: Shield power: 20
Base view: Shield power: 20
Second type: Healing points: 15

Ability runner
Shield power: 20
Healing points: 15
Activated: 2
Powers: 20 15

Boundary checks
Empty: 0
Missing array: -1

Owned action
Healing points: 7
- HealAbility
- GameAbility

Leaving scope
- HealAbility
- GameAbility
- GameAbility
```

Does it match the practical's published final output?

Yes.

If no, record the remaining difference:

No differences.

---

## One real problem I fixed

What happened?

No problems.

What changed?

Nothing needed fixing.

What happened after rebuilding?

The final program worked.

---

## Optional stretch · DashAbility

- [x] Not attempted
- [ ] Attempted: implemented DashAbility with activate() const override
- [ ] Runner works with DashAbility without edits to Runner.cpp

Expected behaviour:

DashAbility would activate using its own function without changing the runner.

---

## Final checklist

- [x] My project was created from an Empty Project.
- [x] All five required files are present in the Visual Studio project.
- [ ] The program builds with v145, C++17, /W4, Debug / x64.
- [x] The initial non-virtual behaviour has been explained.
- [x] activate() is virtual and pure in the final base class.
- [x] Both concrete activate() const declarations use override correctly.
- [x] GameAbility cannot be instantiated as a complete object.
- [x] The base destructor is virtual and has a matching definition.
- [x] The owned dynamically allocated HealAbility is deleted exactly once.
- [x] The runner skips invalid/null/inactive inputs according to the brief.
- [x] The final code contains no deliberate compilation failures.
- [x] The final console output matches the published example.

One concept I can now explain without looking at the code:

Virtual functions allow the correct function to be called even when using a base class pointer or reference.