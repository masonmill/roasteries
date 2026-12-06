# Level 1: nearest roastery

An invented practice problem. It isn't taken from any real test and isn't meant to match
one. Aim for about 2 hours.

**The answer is fixed. First get it right, then get it fast, on one core.**

## How to work

Write your code in `cpp/solution.cc`. That's the only file you edit: it implements
`assign()`, declared in `cpp/util.h`. Leave the harness (`test.cc`, `test_util.*`,
`util.h`, `test.sh`, `test/`) as it is.

```
cd cpp
make test        # build with clang++ -std=c++17 -O3, run every case, report the stages
make debug       # same cases with AddressSanitizer and UBSan (slow; ignore its times)
make clean
```

Needs Xcode's command line tools on your Mac (`xcode-select --install` if `clang++` is
missing). `RUNS=5 make test` times each case 5 times instead of 3, and `LIMIT=60 make test`
changes the per-case time limit from 120 seconds.

## Story

A coffee company runs roasteries and sells beans to cafés. Each café buys from the
nearest roastery that can reach it.

## The function

```cpp
std::vector<int> assign(const std::vector<Roastery>& roasteries,
                        const std::vector<Cafe>& cafes, int range);
```

Return one entry per café, in café order: the id of the roastery that supplies it, or `-1`
if none can. Roastery ids are their indexes in `roasteries`, from 0. `Cafe::demand` isn't
used in this level.

All coordinates are integers. Compare squared distances: a roastery is in range of a café
when `dist² <= range²`.

## The rule

Each café goes to the **nearest** roastery within range (smallest `dist²`). Ties go to the
**lower roastery id**. A café with no roastery in range gets `-1`.

## Stages

Work through three stages, in order. `make test` tells you which ones you've passed.
`solution.cc` starts as a stub that returns `-1` for every café.

1. **Correct.** Every case matches exactly. Write the simplest code you're sure is right.
   Time doesn't count yet, apart from the time limit.
2. **Efficient.** Still every case correct, and `t4_large` runs in under 1 second.
3. **Fast.** Still every case correct. Now push the total time as low as you can, on one
   core. Your score is the sum of your best time per case (best of 3). Only the call to
   `assign()` is timed; loading the files isn't.

## Constraints

- 1 ≤ roasteries ≤ 20,000 and 1 ≤ cafés ≤ 1,000,000
- -1,000,000 ≤ every coordinate ≤ 1,000,000
- 0 ≤ range ≤ 3,000,000

## Worked example (case t0_example)

Range 10. Roasteries: 0 at (0, 0), 1 at (12, 0). Cafés: (1, 0), (2, 1), (6, 0), (11, 2),
(30, 0), (7, 3).

- Cafés 0 and 1 are only in range of roastery 0.
- Café 2 at (6, 0) is exactly 6 from both roasteries. The tie goes to roastery 0.
- Café 3 is only in range of roastery 1.
- Café 4 at (30, 0) is out of range of both, so it gets -1.
- Café 5 at (7, 3) is √58 from roastery 0 and √34 from roastery 1, so roastery 1.

Expected result: `{0, 0, 0, 1, -1, 1}`.

## Test files

Each `test/*.txt` file is one case: a line `name input answer`, with the data in
`test/data/`. An input file starts `N M L D K` (roasteries, cafés, range, then two values
this level ignores), then `N` lines `x y` and `M` lines `x y demand`. An answer file is `M`,
then one roastery id per café. You can add your own cases the same way.

## Pacing

Time-box it to about 2 hours: roughly 30 minutes for Stage 1, then the rest for Stages 2
and 3. Save the last 10 minutes to re-read your code and run `make debug`.
