# 2027 Kia Carnival Hybrid (HDA II) on sunnypilot: changes and test results

As of December 22, 2026. This is a personal test fork for one van. Nobody else has reviewed it, except that the cut-out fix (change 1) is now submitted to sunnypilot as [pull request #619](https://github.com/sunnypilot/opendbc/pull/619).

**Short version**

- The steering cut-outs around 53-54 mph are gone. Stock software blocked 5,940 steering messages over five drives. The fork has blocked none while steering at speed on the drives reviewed so far, including more than 31 minutes at 52.7-54.7 mph.
- The wheel now reaches 95-99% of the requested curvature. It was 76-95% before, and worst at highway speed.
- The first real highway drive went well: about 25 engaged minutes above 55 mph, up to 76 mph.
- Slow, sharp curves are still not reliable. A flaw found in Blendful explains many of the cut corners. The fix (change 10) works in simulation but has not been driven yet.

> **Please do not install this on another car.** It changes the panda's vehicle model and how hard the driver must push to take over. The values come from one Carnival.

## Setup

| | |
|---|---|
| Car | 2027 Kia Carnival Hybrid, HDA II, CAN-FD angle steering (`KIA_CARNIVAL_4TH_GEN`), Hyundai Q harness |
| Device | comma four |
| Base | sunnypilot `618f893`, opendbc `75f8592` (`hkg-angle-steering-2025`) |
| Driving model | Smoked Cheddar |
| Settings | Blendful on, camera offset -0.02 m, live-learned steering delay (about 0.3 s), automatic slowing for curves on (change 11) |

**Code:** [openpilot changes](https://github.com/drewcra/openpilot/compare/stock...kctest) and [opendbc changes](https://github.com/drewcra/opendbc/compare/75f8592e5d33573128f2031935563608a3b2d168...kctest)

## Changes

Every opendbc behavior change below applies only to the Carnival. The Blendful changes are not limited by car.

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

### 7. Blendful: narrower assumed lane (installed December 19)

**Problem:** When only the center line is visible, Blendful assumes a lane width. The stock 3.6 m pushed the van toward the right road edge on narrow roads, where the model put the lane at 2.8-2.9 m.

**Change:** 3.0 m until both lines have been clear enough to measure.

| Simulated, straights at 11-30 mph | 3.6 m | 3.0 m |
|---|---|---|
| Typical gap to right edge | 18 in | 26 in |
| Closest to right edge | 6 in | 12 in |
| Typical gap to center line | 24 in | 16 in |

No center line crossings in that test. Roads with both lines visible at 30-50 mph were unchanged. The trade-off is sitting closer to oncoming traffic when only the center line is visible.

**On the road (December 20):** the 3.0 m value was never in use above 40 mph, because Blendful had measured the real lane by then. It was in use for about 2 minutes at 30-40 mph. On the same roads in the same direction, the van was no closer to the center line than on December 18.

### 8. Blendful: slightly right of center at highway speed (installed December 20)

**Problem:** On a two-lane road at 54 mph with oncoming cars, the van sat centered in its lane, and the driver kept easing it about 5 in to the right.

**Change:** Blendful aims 0.10 m (about 4 in) right of the lane center. The shift fades in from 40 to 47 mph, applies only in lanes wider than about 3.0-3.15 m, and fades out in firm curves.

**Why not a camera offset:** an offset moves the van everywhere, including narrow roads and slow corners, where the van already gets close to the right line. Blendful also pulls most of an offset back toward the lane center on roads with both lines visible.

Simulated on 12 minutes of earlier 45-54 mph driving across four drives, curves included:

| | Now | Shift 0.10 m | Offset -0.04 m |
|---|---|---|---|
| Wide lanes, straight: typical gap to center line | 28.1 in | 30.4 in | 28.9 in |
| Gentle left curves: closest to center line | 6.8 in | 9.5 in | 7.6 in |
| Gentle right curves: closest to right line | 1.1 in | 0.2 in | 0.7 in |
| Narrow lanes | unchanged | unchanged | more right-line touches |

No new line crossings. The shift is smaller than the 5 in the driver chose because many of those roads have narrower lanes, where it is only partly active.

**On the road (December 21-22):** where the shift was active, the van sat about 3-5 in further from the center line than the change on nearby stretches without it, compared by GPS with earlier drives. One earlier drive did not fit that pattern. The cost was one right-line touch of about 4 in, for under a second. At 62-70 mph the van sat about 31 in from the left line and 19 in from the right.

**Known flaw:** the shift also fades out in left curves, which is where the van tends to cut toward oncoming traffic.

### 9. Firmware versions

Added the 2027 Carnival Hybrid HDA II camera and radar versions so the van is recognized.

### 10. Blendful: keep correcting in bends (installed December 22, not yet driven)

**Problem:** When Blendful's trust in the lane lines falls, it lets its correction shrink but not grow. That makes sense when the lines are disappearing. But the rule applied to any drop, even from 0.9999 to 0.9996. In a bend, trust slips a little in nearly every frame, so the correction stayed at zero while the van cut the corner. In two right bends at about 30 mph, the van went more than 2 ft over the right line with both lines clearly visible and no correction at all.

**Change:** The rule applies only when trust is below 0.5. The code is stock Blendful, so other cars may be affected too.

Simulated on recorded video from seven drives:

| Time over the inside line | Before | After |
|---|---|---|
| Gentle curves, 9-20 mph | 23% | 0% |
| Firm curves, 20-30 mph | 13% | 8.5% |
| Firm curves, 30-45 mph | 7.1% | 2.2% |
| 45-80 mph | 0-1.3% | practically unchanged |

In simulation, one of the two bends improved from 19 to 10 in over the line, and the other from 10 in over to 5 in clear.

**Trade-off:** the wheel moves about 12-16% more in firm curves below 45 mph. The slow-speed samples are small (10-60 s each). When the model steers around something, Blendful still lets go as before, checked with synthetic cases at 22-67 mph.

### 11. Automatic slowing for curves (settings only, on since December 22)

sunnypilot's Intelligent Cruise Button Management and Smart Cruise Control Vision are switched on. The comma lowers the set speed before a curve by pressing the cruise buttons, then restores it.

**On the road:** the van accepts the button presses. It slowed from 50 to 34 mph for one set of curves and from 65 to 47 mph on an exit ramp. It reacts late, so the driver must be ready to brake. It works only while cruise is engaged.

## Drives on December 19 (before change 7)

About 23 minutes engaged, up to 56.5 mph:

- No blocked steering messages.
- At 45-55 mph (6.6 minutes), no center line crossing. Two right-line touches of 1-3 in, both in right curves.
- At about 44-45 mph, a few curves were cut by 1-4 in.
- One hard takeover at 24 mph, which led to change 7.

## Drives on December 20 (with change 7, before change 8)

About 35 minutes engaged, up to 54 mph:

- No blocked steering messages while driving. One was logged at about 3 mph.
- More than 7 minutes in the 52.7-54.7 mph band.
- Above 50 mph the van kept a typical 25-28 in from the center line, with the closest at 10 in and no crossings.
- On the same roads in the same direction as December 18, the gap differed by less than 2 in, so changes 6 and 7 did not move the van toward oncoming traffic.
- The driver felt it was a bit close to oncoming traffic at highway speed, which led to change 8.

At three slow spots the driver took over, as expected:

| Spot | What happened | Cause |
|---|---|---|
| Roundabout, 15-18 mph | Cut the curves | No usable lines, so Blendful did almost nothing; the model chose the tight line |
| Sharp right bend by a crosswalk, about 16 mph | Headed for the curb | Same as above. Simulation with changes 2, 3 and 7 undone was no better |
| Residential S-curves, about 20 mph | Up to 9 in over the center line | The model cut the corner; Blendful pushed back at full trust but too gently |

## Drives on December 21 (with change 8)

About 32 minutes engaged, up to 55 mph:

- No blocked steering messages while steering.
- **One important takeover:** a sharp right curve at 49 mph needed about 3.9 m/s² of lateral acceleration, above the 3.6 m/s² safety limit. Steering was held at the limit for about 1.4 s and the van began to drift toward the center line. The driver took over. The limit is deliberately unchanged; this led to change 11.
- The van went 3-5 in over the center line in two left curves at 37 and 49 mph.

## Drives on December 22 (with changes 8 and 11, before change 10)

About 70 minutes engaged, up to 76 mph, including the first real highway driving:

- No steering cut-outs. Two blocked messages were logged at the moment steering was switched off.
- At 62-70 mph (17 minutes) the van practically never touched a line.
- In the left lane of the highway it stayed centered.
- Once, at 73 mph, the driver nudged left while passing a semi. The van then sat up to 8 in over the left edge line for about 3 s before returning.
- Low-speed corners were still the weak point, which led to change 10.

## Tried and not adopted

- **A keep-right rule:** aims for 8 in from the right line above 40 mph and holds it through left curves, with safeguards for road edges and for a lane on the right. In simulation it cut the time within 12 in of the center line from 2.3 to 0.4%, but raised the time over the right line from 0.9 to 2.3%. On hold while changes 10 and 11 are tested.

- **Shorter steering delay (0.20 and 0.15 s):** no practical difference at 30-60 mph in simulation with Blendful on.
- **Other driving models:** 81 were screened in a simulator built on recorded drives. Smoked Cheddar was the best centered on highway straights in the final comparison. North Dakota v2 was better in slow curves but less centered at speed. No model avoided every center line crossing.
- **A guard against cutting the inside line:** it helped one 35 mph curve but not the 40 mph ones, and the first version added wheel wiggle.
- **Limiting or smoothing low-speed steering:** mixed results, with some curves worse.
- **A larger camera offset (-0.04 m):** moved the van less than an inch on highways with both lines, and added right-line touches on narrow roads. Change 8 does the job better.
- **Starting change 8 at 30-35 mph:** not done. Roads at that speed are narrower and have more curves, and where only the center line is visible the shift would push the van toward the road edge. It was not tested below 45 mph.
- **Switching driving models by speed:** not built. A model cannot be swapped mid-drive without losing its memory of the last few seconds, so both would have to run at once, roughly doubling the work on the device. Also, no model tested was clean at all the slow spots: one that was better in the S-curves was much worse at the roundabout.

## Known limits

- **Below 30 mph:** the van can cut sharp curves, sometimes over the center line, and can head for the curb in sharp bends without lane lines. The model itself plans a tight line there, and until change 10 Blendful often failed to push back. An earlier version of this report blamed the model alone; that was incomplete. Change 10 should help where lane lines are visible, but not where there are none.
- **About 40-45 mph:** it can still touch the inside line.
- **Low sun or missing lines:** several models, including Smoked Cheddar, left the lane at one low-sun curve in simulation. Blendful cannot help when it cannot see lines.
- **Sharp curves at speed:** a curve that needs more than 3.6 m/s² cannot be followed. The driver must slow down or take over.
- **Above 55 mph:** about 25 minutes of data, from one day.

## How it was tested

- **Road:** full logs from the van, checking blocked messages, lane position and driver takeovers.
- **Road positions:** drives were matched by GPS so that the same road in the same direction could be compared before and after a change.
- **Simulation:** closed-loop runs on the van's recorded video, some of them on the comma four itself with sunnypilot's own Blendful code. These are good for comparing settings, but exact inches are approximate.
- **Unit tests:** the last full opendbc test run on record (6,036 passed) was before changes 2 and 4 and the final values in change 3. Those were covered by 24 targeted tests on the device. All 15 Blendful tests pass. One stock test was narrowed to match change 10.

Analysis, code and this report were prepared with Claude Code and tested on the road by the van's owner.
