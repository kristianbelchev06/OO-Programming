# Sentry ownership and cache console evidence

**Chapters 4–5 · Practical lab 02**

Name or student identifier: Kristian Belchev
Date (YYYY-MM-DD): 2026-12-10
Visual Studio version: Visual Studio Community 2026
Project or repository location: https://github.com/kristianbelchev06/OO-Programming

## 01 Set up SmartSentryLab

Project name: SmartSentryLab

- [x] `Main.cpp`
- [x] `Bot.h`
- [x] `Bot.cpp`
- [x] `Score.h`
- [x] `Score.cpp`
- [ ] v145, C++17, `/W4`, `/EHsc`, precompiled headers disabled, Debug / x64

**Did the first build succeed?**

Yes, the program builds and runs.

**If you had to fix something, what changed?**

No problems recorded.

**First console output expected:**

```text
Sentry ownership lab
```

## 02 Define a bot and trace its lifetime

**Predict the three Bot 5 lines that should follow the lab heading.**

```text
+ Bot 5
5
- Bot 5
```

**Actual three lines:**

Separate output not recorded.

**What triggers the destructor for the local bot?**

When the bot goes out of scope.

**Did you remove the temporary block before Stage 03?**

The final code does not contain the temporary block.

## 03 Move a unique owner

**Predict before running:**

- Will first be empty after the move? Yes.
- Does second.get() still give the address saved in borrowed? Yes.
- What will squad[0]->id() report? 7.
- Which operation destroys Bot 7? squad.clear().
- How many construction and destruction messages will appear? One of each.

**Expected output for Exclusive ownership:**

```text
Exclusive ownership
+ Bot 7
First empty: true
Same bot: true
Squad bot: 7
- Bot 7
```

The last two lines match the recorded console.

| Checkpoint | Which handle owns Bot 7? | Can the borrowed address still be used? |
|---|---|---|
| Factory result assigned to first | first | Yes |
| Owner moved into second | second | Yes |
| Owner moved into squad | squad | Yes |
| Vector cleared | Nobody | No |

**Why does the borrowed pointer carry no ownership?**

Because it only stores the address.

**Which operation makes its old address unusable, and why?**

squad.clear() because it destroys the bot.

## 04 Share a bot with the HUD

**Prediction:**

- Owners after creating HUD: 2.
- Owners after resetting world: 1.
- hud.reset() destroys the bot.

**Actual output for Shared ownership:**

```text
Shared ownership
+ Bot 20
Owners after HUD: 2
Owners after reset: 1
HUD bot: 20
- Bot 20
```

**Why does Bot 20 survive world.reset()? What ends its lifetime?**

HUD still owns the bot. It is destroyed when HUD resets.

**On paper, what would go wrong if another independent shared_ptr was constructed from world.get()?**

Both pointers could try to delete the same bot.

## 05 Observe a partner with a weak pointer

**Prediction:**

- Partner before reset: 32.
- Partner after reset: -1.
- Does the weak link keep Bot 32 alive? No.

**Actual output for Weak partner:**

```text
Weak partner
+ Bot 31
+ Bot 32
Partner before reset: 32
- Bot 32
Partner after reset: -1
- Bot 31
```

**What does lock() return after Bot 32 is destroyed?**

An empty shared pointer.

**On paper, why would two strong partner links keep both bots alive?**

Because they would keep owning each other.

## 06 Cache a total within one call

The total weight is 12. With four samples the score is 48.

| Prediction | Repeated version | Cached version |
|---|---|---|
| Final score | 48 | 48 |
| Helper calls | 4 | 1 |

**Actual output for Cache check:**

```text
Cache check
Repeated score: 48
Cached score: 48
Repeated calls: 4
Cached calls: 1
Same result: true
```

**Boundary checks:**

| Input | Expected repeated score / calls | Expected cached score / calls | Observed repeated score / calls | Observed cached score / calls | Status |
|---|---|---|---|---|---|
| {2, 4, 6} with 0 samples | 0 / 0 | 0 / 0 | To verify | To verify | Awaiting check |
| Empty weights with 2 samples | 0 / 2 | 0 / 1 | To verify | To verify | Awaiting check |

The expected results are based on the code. Separate console results have not been recorded.

**Why does the saved total stay valid for this call?**

Because the weights do not change.

**How many helper calls did you avoid for the same score?**

Repeated calls: 4.

Cached calls: 1.

4 - 1 = 3 calls avoided.

**Elapsed-time follow-up:**

- I would time both scoring functions in milliseconds without console printing.
- I would use the same weights {2, 4, 6}, sample count 100000 and 20 repetitions for both versions in Release mode. I would compare the median time.

## 07 Verify and save your work

- [ ] The project builds in Debug / x64 with the Stage 01 settings and all five files.
- [x] The ownership examples produce the expected visible results.
- [x] I used smart-pointer cleanup and never dereferenced an empty owner or an expired borrowed address.
- [ ] Repeated and cached scoring agree in all required cases.
- [ ] The cached version calls the helper exactly once for a positive sample count and zero times otherwise.
- [x] The final code has the lab heading and four sections in order. The temporary Bot 5 block is gone and the scoring inputs are restored.
- [ ] I saved the editable solution, project files, source and evidence.

**Does the final console output match the lab?**

Yes, the visible output matches.

**Remaining difference, if any:**

No visible differences.

**One class or ownership idea I can explain in my own words:**

A unique pointer has one owner, a shared pointer can have multiple owners and a weak pointer does not own the object.

## Optional extension Clone an ability

**Attempted / not attempted:**

No.

**Original and clone powers before and after changing only the clone to 15:**

The original keeps its power and the clone changes to 15.

**Result of the live-address comparison:**

The addresses should be different.

**Where did you call clone() through the base interface, and how did the checked cast establish the clone's derived type?**

clone() can be called through a base pointer. dynamic_cast checks the derived type.

**Temporary output removed and core transcript rechecked:**

The core program builds and runs.

## Optional extension Profile the scoring workload

**Attempted / not attempted:**

No.

**Build configuration, version of the ProfileProbe candidate and command arguments:**

Release / x64 would be used for profiling.

**One profiler function row, CPU value and unit:**

No profiler measurement recorded.

**One limitation of the capture or workload:**

Other running programs can affect the results.