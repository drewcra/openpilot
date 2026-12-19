# 2027 Kia Carnival Hybrid (HDA II) on sunnypilot: changes and test results

As of December 19, 2026. This is a personal test fork for one van. Nobody else has reviewed it.

**Short version**

- The steering cut-outs around 53-54 mph are gone. Stock software blocked 5,940 steering messages over five drives. The fork has blocked none while moving on the drives reviewed so far, including more than 14 minutes at 52.7-54.7 mph.
- The wheel now reaches 95-99% of the requested curvature. It was 76-95% before, and worst at highway speed.
- Slow, sharp curves are still not reliable, and there is almost no data above 55 mph.

> **Please do not install this on another car.** It changes the panda's vehicle model and how hard the driver must push to take over. The values come from one Carnival.

## Setup

| | |
|---|---|
| Car | 2027 Kia Carnival Hybrid, HDA II, CAN-FD angle steering (`KIA_CARNIVAL_4TH_GEN`), Hyundai Q harness |
| Device | comma four |
| Base | sunnypilot `618f893`, opendbc `75f8592` (`hkg-angle-steering-2025`) |
| Driving model | Smoked Cheddar |
| Settings | Blendful on, camera offset -0.02 m, live-learned steering delay (about 0.29 s) |

**Code:** [openpilot changes](https://github.com/drewcra/openpilot/compare/stock...kctest) and [opendbc changes](https://github.com/drewcra/opendbc/compare/75f8592e5d33573128f2031935563608a3b2d168...kctest)

## Changes

Every opendbc behavior change below applies only to the Carnival. The two Blendful changes are not limited by car.

### 1. Panda vehicle model: fixes the cut-outs

**Problem:** The Carnival had no entry in the panda's angle-model table, so the panda checked it as a Kia Sportage. The car controller used the Carnival's own numbers. Where the two disagreed, the panda blocked steering, sometimes for several seconds. This happened at about 53-54 mph, and in curves at about 35-45 mph.

**Change:** Added a Carnival entry as model ID 12. ID 11 is left for the Palisade LX3 port. The entry is used only when angle steering is detected, so torque-steered 2022-24 Carnivals are not switched to angle steering.

**Result:** Replaying the same five stock drives through the panda code with the Carnival entry gave zero blocks. Road results are in the summary above.

### 2. Full steering strength

**Problem:** The steering strength ceiling was 0.85, and the wheel fell short of the request as speed rose.

**Change:** The ceiling is 1.0 when the driver is not steering.

| Speed | Requested curvature reached, before | After |
|---|---|---|
| 16-25 mph | 95% | 99% |
| 25-34 mph | 89% | 99% |
| 34-43 mph | 86% | 97% |
| 43-56 mph | 76% | 95% |

The "after" column was measured when the higher ceiling applied only above about 20-25 mph. It now applies at all speeds.

### 3. Resting hands and driver takeover

**Problem:** The torque sensor shows bursts of up to about 300 units with no hands on the wheel, and a resting hand reads about 175-250. Both weakened the steering in the middle of curves.

**Change:**
- Torque bursts shorter than 0.2 s are ignored, unless they reach 350.
- Full strength holds up to 200-250 units, depending on speed. Handoff starts at 250-300 and is complete by 450-600.
- The "driver is steering" threshold is 300 instead of 175.

**Trade-off:** The driver must push more firmly before the system yields. The handoff builds on Aron613's Palisade LX3 work.

### 4. Steer ratio 17.5 instead of 14.23

**Problem:** The learned ratio on this van is 17.4-18.5. With the factory value, the steering limits cut in about 22% earlier than intended.

**Change:** 17.5 in both the car code and the panda. The 3.6 m/s² lateral acceleration limit itself is unchanged, but the panda now allows larger wheel angles. This one deserves the closest review.

### 5. Less low-speed smoothing

**Problem:** The 0.2 s command filter made the wheel trail the request, which contributed to "turn exceeds limit" alerts in ordinary slow turns.

**Change:** A shorter filter above about 4.5 mph.

### 6. Blendful: smoother gentle curves

**Problem:** Blendful's correction had no smoothing in curves, which added wheel wiggle at 40-45 mph.

**Change:** Up to 0.25 s of smoothing in gentle curves. It fades in from 25 to 40 mph and out in sharper curves. The model's own steering is not delayed.

**Result:** Estimated wiggle at 40-50 mph fell from 0.22° to 0.16°. That is an offline estimate. On later drives, the driver felt less "fighting itself" in 40-45 mph corners.

### 7. Blendful: narrower assumed lane (installed December 19, not yet driven)

**Problem:** When only the center line is visible, Blendful assumes a lane width. The stock 3.6 m pushed the van toward the right road edge on narrow roads, where the model put the lane at 2.8-2.9 m.

**Change:** 3.0 m until both lines have been clear enough to measure.

| Simulated, straights at 11-30 mph | 3.6 m | 3.0 m |
|---|---|---|
| Typical gap to right edge | 18 in | 26 in |
| Closest to right edge | 6 in | 12 in |
| Typical gap to center line | 24 in | 16 in |

No center line crossings in that test. Roads with both lines visible at 30-50 mph were unchanged. The trade-off is sitting closer to oncoming traffic when only the center line is visible.

### 8. Firmware versions

Added the 2027 Carnival Hybrid HDA II camera and radar versions so the van is recognized.

## Latest drives (December 19, before change 7)

About 23 minutes engaged, up to 56.5 mph:

- No blocked steering messages.
- At 45-55 mph (6.6 minutes), no center line crossing. Two right-line touches of 1-3 in, both in right curves.
- At about 44-45 mph, a few curves were cut by 1-4 in.
- One hard takeover at 24 mph, which led to change 7.

## Tried and not adopted

- **Shorter steering delay (0.20 and 0.15 s):** no practical difference at 30-60 mph in simulation with Blendful on.
- **Other driving models:** 81 were screened in a simulator built on recorded drives. Smoked Cheddar was the best centered on highway straights in the final comparison. North Dakota v2 was better in slow curves but less centered at speed. No model avoided every center line crossing.
- **A guard against cutting the inside line:** it helped one 35 mph curve but not the 40 mph ones, and the first version added wheel wiggle.
- **Limiting or smoothing low-speed steering:** mixed results, with some curves worse.

## Known limits

- **Below 30 mph:** the van can cut sharp curves, sometimes over the center line. In the worst one traced, the model itself planned that path.
- **About 40-45 mph:** it can still touch the inside line.
- **Low sun or missing lines:** several models, including Smoked Cheddar, left the lane at one low-sun curve in simulation. Blendful cannot help when it cannot see lines.
- **Above 55 mph:** only seconds of data.

## How it was tested

- **Road:** full logs from the van, checking blocked messages, lane position and driver takeovers.
- **Simulation:** closed-loop runs on the van's recorded video, some of them on the comma four itself with sunnypilot's own Blendful code. These are good for comparing settings, but exact inches are approximate.
- **Unit tests:** the last full opendbc test run on record (6,036 passed) was before changes 2 and 4 and the final values in change 3. Those were covered by 24 targeted tests on the device. All 12 Blendful tests pass.

Analysis, code and this report were prepared with Claude Code and tested on the road by the van's owner.
