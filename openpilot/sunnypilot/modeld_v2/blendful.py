"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import numpy as np

from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.modeld_v2.constants import ModelConstants

# Carnival fork: assume a 3.0 m lane, not the stock 3.6 m, until both lines have been clear enough to measure it.
# This width is all Blendful has when only the centre line is visible, and it is forgotten below 11 mph or when
# disengaged. On narrow roads without an edge line the model put the lane at 2.8-2.9 m, so 3.6 m steered the van
# toward the right road edge and mailboxes (route 2c, takeover at 24 mph). In closed-loop sim on that road, 3.0 m
# moved the closest right-edge gap from 6 to 12 in with no centre line crossings; 2.8 m sat closer to oncoming
# traffic for no gain. Roads with both lines clear still use the measured width.
LANE_WIDTH_DEFAULT = 3.0  # m
LANE_WIDTH_CLIP = (2.8, 4.5)  # m
LOOKAHEAD_TIME = 1.5  # s
# Carnival fork: at highway speed aim slightly right of the lane centre, for more room to oncoming traffic. At 54 mph
# with oncoming cars the driver kept easing the van about 5 in right of where Blendful centered it (route 2f).
# A CameraOffset would also move the van in slow turns and narrow lanes, where it already touches the right line, so
# this fades in from 40 to 47 mph, only in lanes wider than about 3 m, and fades out in firm curves.
# Raised from 0.10 to 0.20 m for two-lane roads with oncoming trucks, at the driver's request. In closed-loop sim at
# 47-59 mph the typical gap to the left line went from 30 to 33 in and to the right line from 19 to 16 in (worst 5%:
# 12 to 10 in), with no added wheel movement.
HIGHWAY_RIGHT_SHIFT = 0.20  # m
# Above freeway speed the shift eases back to 0.10 m, the value already driven there. Roads with oncoming traffic are
# nearly all posted at 55 mph or less; on a divided highway the driver does not want the van leaning toward the lane
# on its right while in the left lane. In closed-loop sim at 65-70 mph the gap to the right line went from 18 to 20 in
# and to the left line from 34 to 32 in, with nothing changed below 60 mph and no step through the fade.
HIGHWAY_SHIFT_FAST = 0.10  # m
HIGHWAY_SHIFT_FAST_SPEEDS = (26.8, 29.5)  # m/s, 60 -> 66 mph
# Another 0.20 m where there is room beyond the right line (a shoulder). On Dec 28 (routes 43, 45: rural two-lane roads
# with oncoming trucks) the driver nudged the van right about 31 times above 45 mph, from 25 to 36 in off the centre line.
# Needs a clear right line and a clearly seen road edge beyond it, and is gone by freeway speed. It also works in lanes
# a little narrower than HIGHWAY_SHIFT_LANE_WIDTHS, because the shoulder is the margin there.
# Closed-loop sim on 19 min of road, Dec 25-28: typical gap to the centre line on two-lane roads up 3-6 in (Dec 28
# highway 25 -> 31 in, right line 16 -> 10 in), no change above 66 mph. 0.10 m gave only 1-3 in.
# It does not know about cyclists, walkers or stopped cars on the shoulder.
# Switched off (0.0) on 2027-01-01. With it the van rode 7-9 in from the right line on two-lane roads (routes 47, 4c, 4e)
# and the van's own driver attention warning ("Consider taking a break") fired up to 24 times a drive: its attention
# level falls fastest with the van's side within about 12 in of a line, and hardly at all beyond 16 in. Closed-loop sim
# on five 54-59 mph stretches of those drives: gap to the right line 6-10 in -> 13-17 in, left line 34-39 -> 28-32 in.
# Set it back to 0.20 to restore the shoulder shift.
SHOULDER_SHIFT = 0.0  # m
SHOULDER_LANE_WIDTHS = (2.75, 2.90)  # m
SHOULDER_ROOM = (0.3, 0.6)  # m from the right line to the road edge: none below, full above
SHOULDER_TAU = 2.0  # s, the seen edge jumps at driveways
HIGHWAY_SHIFT_SPEEDS = (17.9, 21.0)  # m/s, 40 -> 47 mph
HIGHWAY_SHIFT_LANE_WIDTHS = (2.95, 3.15)  # m
HIGHWAY_SHIFT_LAT_ACCEL = (0.5, 1.2)  # m/s^2
MIN_LOOKAHEAD = 10.0  # m
MIN_SPEED = 5.0  # m/s
LINE_STD = (0.2, 0.6)
POINT_STD = 0.1
YIELD = (0.2, 0.45)
# Carnival fork: keep some smoothing on the correction in curves. Stock smoothing is 0.5 s on straights but
# fell to 0 s above 0.53 m/s^2, so in gentle 40-45 mph curves the frame-to-frame lane fit went straight to the
# wheel and added about as much wiggle as the model's own (route 26: 0.22 deg -> about 0.16 deg estimated at 40-50 mph with 0.25 s).
# Only this lane-centering nudge is smoothed; the model's own curvature is untouched, so turn-in is not delayed.
# Closed-loop sim showed a flat 0.25 s let the van drift up to 2.4 in closer to a line in sub-25 mph turns and
# sharper curves, where a prompt correction matters more, so the floor fades in from 25 to 40 mph and fades
# out again in sharper curves (1.0 to 1.5 m/s^2). Below 25 mph and in sharp curves Blendful is stock.
CURVE_SMOOTHING = 0.25  # s
CURVE_SMOOTHING_SPEEDS = (11.2, 17.9)  # m/s, 25 -> 40 mph
CURVE_SMOOTHING_LAT_ACCEL = (1.0, 1.5)  # m/s^2, gentle curves only
# Carnival fork: below this trust the correction may only shrink, so a lane fit that is falling apart cannot steer the van.
# Stock applied that whenever trust fell at all. In a bend it slips a little nearly every frame (0.9999 to 0.9996), which
# held the correction at zero while the van cut the corner: route 34, 29 and 32 mph right bends, over 2 ft past the line
# with both lines clear. In closed-loop sim this cut inside line crossings in firm 30-45 mph curves from 7.1 to 2.2%,
# with no practical change at 45-80 mph. The wheel moves 12-16% more in firm curves below 45 mph.
LET_GO_TRUST = 0.5
# Carnival fork: left-line floor. When the left line is seen clearly and the van's left side is close to it, the push
# away from that line keeps at least this much trust, whatever the one-line half weight or the going-around yield say.
# Why: route 3a, 39 mph, 12 s within 1-8 in of the centre line with both lines seen, because going_around had latched
# and held trust at 0; nine shorter cases at 33-52 mph where the right line was faint and trust was 0-0.5.
# It only ever adds push to the right, and only above 30 mph, so slow manoeuvres around parked cars are untouched.
# The band was 8-16 in at first. On a road with only a centre line (route 3e, 33-35 mph) trust sat at the one-line
# half weight and the van rode 10-14 in from that line for 21 s. With full floor out to 16 in, closed-loop sim cut the
# time within 12 in of the line there from 42% to 5%, and changed nothing on 16 min of other roads at 31-73 mph.
LEFT_FLOOR_PROB = 0.7
LEFT_FLOOR_GAP = (0.40, 0.55)  # m from the van's left side to the line: full floor at 16 in, none at 22 in
LEFT_FLOOR_SPEEDS = (12.5, 14.5)  # m/s, 28 -> 32 mph
VAN_LEFT = 0.95  # m from the camera to the van's left side
# Carnival fork: share a narrow road. With only the left line visible the target comes from an assumed lane width, which
# knows nothing about where the pavement ends. On a narrow back road with no right line (route 40, 11-20 min, 33-50 mph)
# that target, held by the left-line floor, was often past the middle of the room there was, and the driver pushed back
# to the left 20 times. When the right road edge is seen clearly and the right line is not, the target now stops halfway
# between the left line and the road edge. It never aims closer to the left line than EDGE_MIN_HALF.
EDGE_STD = (0.3, 0.7)  # m, road edge uncertainty: full effect below, none above
EDGE_LINE_PROB = (0.3, 0.7)  # needs the left line, and fades out as the right line becomes clear
# 14 in rather than 10 in, because oncoming traffic matters more than the road edge: in closed-loop sim on route 40 it
# brought time over the centre line back to what it was without this rule (0.6%, against 0.9% at 10 in), and time past
# the road edge was still 5.9% instead of 9.9% (4.1% at 10 in).
EDGE_MIN_HALF = VAN_LEFT + 0.3556  # m from the left line to the camera: 14 in from the line to the van's side
X_IDXS = np.array(ModelConstants.X_IDXS)


def curve_smoothing(v_ego: float, lat_accel: float) -> float:
  return CURVE_SMOOTHING * float(np.interp(v_ego, CURVE_SMOOTHING_SPEEDS, [0.0, 1.0]) * np.interp(lat_accel, CURVE_SMOOTHING_LAT_ACCEL, [1.0, 0.0]))


def highway_right_shift(v_ego: float, lane_width: float, lat_accel: float) -> float:
  return float(np.interp(v_ego, HIGHWAY_SHIFT_FAST_SPEEDS, [HIGHWAY_RIGHT_SHIFT, HIGHWAY_SHIFT_FAST])) * float(np.interp(v_ego, HIGHWAY_SHIFT_SPEEDS, [0.0, 1.0]) * np.interp(lane_width, HIGHWAY_SHIFT_LANE_WIDTHS, [0.0, 1.0]) *
                                     np.interp(lat_accel, HIGHWAY_SHIFT_LAT_ACCEL, [1.0, 0.0]))


def shoulder_shift(v_ego: float, lane_width: float, lat_accel: float, room: float) -> float:
  shift = SHOULDER_SHIFT * room * np.interp(v_ego, HIGHWAY_SHIFT_SPEEDS, [0.0, 1.0]) * np.interp(v_ego, HIGHWAY_SHIFT_FAST_SPEEDS, [1.0, 0.0])
  return float(shift * np.interp(lane_width, SHOULDER_LANE_WIDTHS, [0.0, 1.0]) * np.interp(lat_accel, HIGHWAY_SHIFT_LAT_ACCEL, [1.0, 0.0]))


class Blendful:
  def __init__(self):
    self.lane_width = FirstOrderFilter(LANE_WIDTH_DEFAULT, 10.0, DT_MDL, initialized=False)
    self.line_gone = FirstOrderFilter(np.zeros(2), 2.0, DT_MDL)
    self.line_probs_slow = FirstOrderFilter(np.zeros(2), 3.0, DT_MDL)
    self.line_probs = FirstOrderFilter(np.zeros(2), 0.5, DT_MDL)
    self.usual_offset = FirstOrderFilter(0.0, 10.0, DT_MDL, initialized=False)
    self.shoulder = FirstOrderFilter(0.0, SHOULDER_TAU, DT_MDL)  # 0-1, room to the right of the right line
    self.going_around = False
    self.since_turning = 0.0
    self.trust = 0.0
    self.line_trust = 0.0
    self.dk = 0.0 # delta kappa; difference between lane center and model plan
    self.l_prob = 0.0
    self.r_prob = 0.0
    self.model_curvature = 0.0
    self.smooth = 0.0 # smooths the correction target: 0.5 s below .18 lat accel, curve_smoothing() above .53
    self.curvature = 0.0

  def update(self, model_output: dict[str, np.ndarray], v_ego: float, active: bool, model_curvature: float, enabled: bool = True) -> float:
    self.l_prob = self.r_prob = 0.0
    self.model_curvature = model_curvature
    if not enabled:
      if self.curvature or self.trust:
        self.__init__()
      return 0.0
    fading = not active or v_ego < MIN_SPEED
    if fading:
      self.trust = self.line_trust = 0.0
      self.usual_offset.initialized = False
      self.lane_width.initialized = False
      self.shoulder.x = 0.0
      self.going_around = False
    target = 0.0 if fading else self._target(model_output, v_ego, model_curvature)
    target = self.smooth = self.smooth + (target - self.smooth) * DT_MDL / (DT_MDL + np.interp(abs(model_curvature) * v_ego ** 2, [0.18, 0.53], [0.5, curve_smoothing(v_ego, abs(model_curvature) * v_ego ** 2)]))
    build = 0.5 / max(v_ego, 1.0) ** 2 * DT_MDL  # jerk over 1 second
    release = (0.5 if fading else 2.0) / max(v_ego, 1.0) ** 2 * DT_MDL  # lets go fast, but past zero it builds like any other pull
    k = self.curvature
    self.curvature = float(np.clip(target, max(k - release, -build) if k > 0 else k - build, min(k + release, build) if k < 0 else k + build))
    return self.curvature

  def _shoulder_room(self, model_output: dict[str, np.ndarray], right: np.ndarray, at: float) -> float:
    if 'road_edges' not in model_output or 'road_edges_stds' not in model_output:
      return 0.0
    room = np.interp(at, X_IDXS, model_output['road_edges'][0, 1, :, 0] - right)
    std = np.interp(at, X_IDXS, model_output['road_edges_stds'][0, 1, :, 0])
    return float(np.interp(room, SHOULDER_ROOM, [0.0, 1.0]) * np.interp(std, EDGE_STD, [1.0, 0.0]) * np.interp(self.r_prob, EDGE_LINE_PROB, [0.0, 1.0]))

  def _share_road(self, model_output: dict[str, np.ndarray], left: np.ndarray, center: np.ndarray, at: float, idx) -> np.ndarray:
    if 'road_edges' not in model_output or 'road_edges_stds' not in model_output:
      return center
    edge = model_output['road_edges'][0, 1, :, 0]
    std = np.interp(at, X_IDXS, model_output['road_edges_stds'][0, 1, :, 0])
    weight = float(np.interp(std, EDGE_STD, [1.0, 0.0]) * np.interp(self.l_prob, EDGE_LINE_PROB, [0.0, 1.0]) *
                   np.interp(self.r_prob, EDGE_LINE_PROB, [1.0, 0.0]))
    limit = left[idx] + np.maximum((edge[idx] - left[idx]) / 2, EDGE_MIN_HALF)
    return center - weight * np.maximum(center - limit, 0.0)

  def _target(self, model_output: dict[str, np.ndarray], v_ego: float, model_curvature: float) -> float:
    lookahead = max(v_ego * LOOKAHEAD_TIME, MIN_LOOKAHEAD)
    lines = model_output['lane_lines'][0, :, :, 0]
    stds = model_output['lane_lines_stds'][0, :, :, 0]

    lone_weight = np.interp(abs(model_curvature) * v_ego ** 2, [0.18, 0.53], [0.5, 1.0])  # 0.5 on straights, 1.0 in curves
    probs = self.line_probs.update(model_output['lane_lines_prob'][0, 1::2][1:3])
    absent = (probs < 0.3) & (lone_weight > 0.5)
    gone = self.line_gone.update((model_output['lane_lines_prob'][0, 1::2][1:3] < 0.3).astype(float))
    missing = np.where(absent, 1.0, gone)
    dropping = bool(np.any((probs < 0.6 * self.line_probs_slow.update(model_output['lane_lines_prob'][0, 1::2][1:3])) & ~absent))
    l_prob = float(probs[0] * np.interp(np.interp(0.5 * lookahead, X_IDXS, stds[1]), LINE_STD, [1.0, 0.0]))
    r_prob = float(probs[1] * np.interp(np.interp(0.5 * lookahead, X_IDXS, stds[2]), LINE_STD, [1.0, 0.0]))
    self.l_prob, self.r_prob = l_prob, r_prob
    # one line steadily on its own still centers at lone_weight. a line that is disappearing gives control back to laneless
    if missing[1] > 0.8 and l_prob > 0.5:
      lane_trust = l_prob * lone_weight
    elif missing[0] > 0.8 and r_prob > 0.5:
      lane_trust = r_prob * lone_weight
    elif dropping:
      lane_trust = min(l_prob, r_prob)
    else:
      lane_trust = l_prob + r_prob - l_prob * r_prob
    if lone_weight > 0.5 and lane_trust < self.line_trust:
      lane_trust = self.line_trust + (lane_trust - self.line_trust) * DT_MDL / (lone_weight - 0.5 + DT_MDL)
    self.line_trust = lane_trust
    left_floor = 0.0
    if l_prob > LEFT_FLOOR_PROB:
      left_floor = l_prob * float(np.interp(-lines[1, 0] - VAN_LEFT, LEFT_FLOOR_GAP, [1.0, 0.0]) * np.interp(v_ego, LEFT_FLOOR_SPEEDS, [0.0, 1.0]))
    if lane_trust <= 0.0 and left_floor > 0.0:
      lane_trust = 1e-3  # keep fitting: the floor below decides
    if lane_trust <= 0.0:
      self.trust = 0.0
      return 0.0
    if l_prob + r_prob <= 0.0:  # keep the last fit while trust lets go
      self.trust = min(self.trust, lane_trust)
      return float(self.trust * self.dk)

    win = (X_IDXS >= 0.5 * lookahead) & (X_IDXS <= 1.5 * lookahead)
    x = X_IDXS[win]
    half_width = self.lane_width.x / 2
    if l_prob * r_prob > 0.5:
      width = np.interp(lookahead, X_IDXS, lines[2]) - np.interp(lookahead, X_IDXS, lines[1])
      self.lane_width.update(float(np.clip(width, *LANE_WIDTH_CLIP)))
      half_width = np.clip(lines[2, win] - lines[1, win], *LANE_WIDTH_CLIP) / 2
    l_var = stds[1, win] ** 2 / max(l_prob, 1e-4)
    r_var = stds[2, win] ** 2 / max(r_prob, 1e-4)
    center = (r_var * (lines[1, win] + half_width) + l_var * (lines[2, win] - half_width)) / (l_var + r_var)
    lat_accel = abs(model_curvature) * v_ego ** 2
    shoulder = self.shoulder.update(self._shoulder_room(model_output, lines[2], 0.5 * lookahead))
    shift = highway_right_shift(v_ego, self.lane_width.x, lat_accel) + shoulder_shift(v_ego, self.lane_width.x, lat_accel, shoulder)
    center = self._share_road(model_output, lines[1], center + shift, 0.5 * lookahead, win)
    weight = 1.0 / (l_var * r_var / (l_var + r_var) + POINT_STD ** 2)

    # Fit curvature to place the plant in center: e ~ dk x^2 / 2
    plan_x = np.interp(x, model_output['plan'][0, :, 0], model_output['plan'][0, :, 1])
    plan_share = np.interp(abs(model_curvature) * lookahead ** 2 / 2, [0.5, 2.0], [0.3, 0.5]) # up to 50% plan y vs curvature parabola in sharp curves
    error = np.clip(center - ((1 - plan_share) * model_curvature * x ** 2 / 2 + plan_share * plan_x), -1.0, 1.0)
    dk = 2.0 * np.sum(weight * error * x ** 2) / np.sum(weight * x ** 4)

    # A model planning to end up further from its usual spot in the lane than the plant is now is likely going around something
    hw_now = np.clip(lines[2, 0] - lines[1, 0], *LANE_WIDTH_CLIP) / 2 if l_prob * r_prob > 0.5 else self.lane_width.x / 2
    center_now = (l_prob * (lines[1, 0] + hw_now) + r_prob * (lines[2, 0] - hw_now)) / (l_prob + r_prob) + shift
    center_now = float(self._share_road(model_output, lines[1], center_now, 0.5 * lookahead, 0))
    plan_y = np.interp(lookahead, model_output['plan'][0, :, 0], model_output['plan'][0, :, 1])
    offset = plan_y - np.interp(lookahead, x, center)
    if min(gone) > 0.5:  # both lines gone: turns, intersections, relearn ideal model position
      self.usual_offset.initialized = False
    usual = self.usual_offset.x if self.usual_offset.initialized else offset
    swerve = abs(offset - usual) - 0.25 * abs(model_curvature) * lookahead ** 2 / 2
    away = swerve - abs(-center_now - usual)
    lane_curvature = 2.0 * np.polyfit(x, center, 2)[0]
    inside_curve = abs(lane_curvature) * lookahead ** 2 / 2 > 0.1 and (offset - usual) * lane_curvature > 0
    self.since_turning = 0.0 if abs(model_curvature) * lookahead ** 2 / 2 > 0.5 else self.since_turning + DT_MDL
    if inside_curve:
      self.going_around = False
    elif away > YIELD[0] and self.since_turning > 2.0:
      self.going_around = True
    elif swerve < YIELD[0] / 2:
      self.going_around = False
    self.usual_offset.update_alpha(20.0 if self.going_around else 10.0)
    self.usual_offset.update(offset)

    if inside_curve:
      lane_trust *= np.interp(abs(offset) - abs(center_now) - 0.25 * abs(model_curvature) * lookahead ** 2 / 2, (0.5, 1.0), [1.0, 0.0])
    else:
      lane_trust *= np.interp(swerve, (YIELD[0] / 2, YIELD[0]), [1.0, 0.0]) if self.going_around else np.interp(away, YIELD, [1.0, 0.0])

    if dk > 0.0:  # positive pushes right, away from the left line
      lane_trust = max(lane_trust, left_floor)
    if lane_trust < min(self.trust, LET_GO_TRUST):
      dk = float(np.clip(dk, min(self.dk, 0.0), max(self.dk, 0.0)))
    self.trust = lane_trust if lane_trust < self.trust else self.trust + (lane_trust - self.trust) * DT_MDL / (1.5 + DT_MDL)
    self.dk = dk
    return float(self.trust * dk)