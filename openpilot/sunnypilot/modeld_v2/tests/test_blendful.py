"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import numpy as np

from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
import openpilot.sunnypilot.modeld_v2.blendful as blendful
from openpilot.sunnypilot.modeld_v2.blendful import Blendful, EDGE_MIN_HALF, SHOULDER_SHIFT, shoulder_shift, HIGHWAY_RIGHT_SHIFT, HIGHWAY_SHIFT_FAST, LET_GO_TRUST, highway_right_shift
from openpilot.sunnypilot.modeld_v2.constants import ModelConstants

X = np.array(ModelConstants.X_IDXS)
BUILD, RELEASE = 0.5, 2.0


def frame(center=0.0, plan=0.0, k=0.0, probs=(0.9, 0.9), stds=(0.1, 0.1), width=3.5):
  road = k * X ** 2 / 2
  lines = np.zeros((1, 4, 33, 2))
  lane_stds = np.ones((1, 4, 33, 2))
  for i, off in enumerate((-1.5 * width, -width / 2, width / 2, 1.5 * width)):
    lines[0, i, :, 0] = road + center + off
  lane_stds[0, 1, :, 0], lane_stds[0, 2, :, 0] = stds
  lane_probs = np.zeros((1, 8))
  lane_probs[0, 3], lane_probs[0, 5] = probs
  path = np.zeros((1, 33, 3))
  path[0, :, 0] = X
  path[0, :, 1] = road + plan * np.clip(X / 10, 0, 1)
  return {'lane_lines': lines, 'lane_lines_stds': lane_stds, 'lane_lines_prob': lane_probs, 'plan': path}


def drive(bf, seconds, v=20.0, k=0.0, **kw):
  out = [bf.update(frame(k=k, **kw), v, True, k) for _ in range(int(seconds / DT_MDL))]
  return np.array(out) * v ** 2  # m/s^2


class TestBlendful(OpenpilotTestCase):
  def setup_method(self):
    self.bf = Blendful()

  def test_centered_adds_nothing(self):
    push = drive(self.bf, 5.0, v=15.0)  # below the speeds where the highway right shift starts
    assert self.bf.trust > 0.9
    assert np.abs(push).max() < 1e-3

  def test_pulls_toward_lane_center(self):
    push = drive(self.bf, 5.0, center=0.5)
    assert push[-1] > 0.02  # + y side, where the lane center is
    assert self.bf.trust > 0.9
    assert np.all(np.diff(push) <= BUILD * DT_MDL + 1e-9)

  def test_flipping_sides_builds_slowly(self):
    k = 0.002  # 0.8 m/s^2 at 20 m/s
    drive(self.bf, 5.0, k=k, center=0.5)
    push = drive(self.bf, 5.0, k=k, center=-0.5)
    rate = np.diff(push) / DT_MDL
    assert push[-1] < 0
    assert np.all(rate >= -RELEASE - 1e-6)
    assert np.all(rate[push[:-1] <= 0] >= -BUILD - 1e-6)  # once past zero it builds
    crossing = push[1:][(push[:-1] > 0) & (push[1:] <= 0)]
    assert len(crossing) and np.all(crossing >= -BUILD * DT_MDL - 1e-9)

  def test_weak_lines_drive_laneless(self):
    clear = drive(Blendful(), 5.0, center=0.5)[-1]
    faint = Blendful()
    push = drive(faint, 5.0, center=0.5, probs=(0.1, 0.1))
    assert faint.trust < 0.25 and abs(push[-1]) < 0.25 * clear  # faint lines = trust and push scale down
    blurry = Blendful()
    push = drive(blurry, 5.0, center=0.5, stds=(0.8, 0.8))
    assert blurry.trust == 0.0 and np.abs(push).max() < 1e-6  # lines too uncertain = laneless

  def test_lone_line_holds_through_a_blink_in_a_curve(self):
    k, v = 1 / 20, 6.0
    drive(self.bf, 6.0, v=v, k=k, plan=0.4, probs=(0.9, 0.05))
    before = self.bf.trust
    drive(self.bf, 0.25, v=v, k=k, plan=0.4, probs=(0.1, 0.05), stds=(1.0, 0.1))
    bottom = self.bf.trust
    drive(self.bf, 2.0, v=v, k=k, plan=0.4, probs=(0.9, 0.05))
    assert before > 0.5
    assert bottom > 0.5 * before  # keeps latched through flicker
    assert self.bf.trust > 0.85 * before

  def test_yields_when_the_model_goes_around(self):
    drive(self.bf, 6.0)
    push = drive(self.bf, 3.0, plan=0.8)
    assert self.bf.going_around
    assert self.bf.trust < 0.05
    assert abs(push[-1]) < 0.01

  def test_fit_does_not_grow_while_trust_falls(self):
    # Carnival fork: only once trust is really low, see LET_GO_TRUST
    drive(self.bf, 5.0, center=0.3)
    checked = 0
    for i in range(80):
      dk, trust = self.bf.dk, self.bf.trust
      p = max(0.9 - 0.02 * i, 0.05)
      self.bf.update(frame(center=0.3 + 0.004 * i, probs=(p, p)), 20.0, True, 0.0)
      if self.bf.trust < min(trust, LET_GO_TRUST):
        checked += 1
        assert abs(self.bf.dk) <= abs(dk) + 1e-12
    assert checked > 5

  def test_corrects_while_trust_slips_slightly_in_a_bend(self):
    # Carnival fork: both lines clear, trust slipping a hair every frame, van cutting a 1.5 m/s^2 right bend at 30 mph
    k, v = 0.0083, 13.4
    drive(self.bf, 20.0, v=v, k=k, center=0.1, probs=(0.99, 0.99))
    for i in range(40):
      p = 0.99 - 0.002 * (i + 1)
      push = self.bf.update(frame(k=k, center=0.1 - 0.015 * (i + 1), probs=(p, p)), v, True, k) * v ** 2
    assert self.bf.trust > 0.9
    assert push < -0.05  # back toward the lane centre on the left

  def test_toggle_off_returns_zero_and_resets(self):
    drive(self.bf, 5.0, center=0.5)
    assert self.bf.curvature != 0.0
    assert self.bf.update(frame(center=0.5), 20.0, True, 0.0, enabled=False) == 0.0
    assert self.bf.curvature == 0.0 and self.bf.trust == 0.0

  def test_fades_below_min_speed(self):
    drive(self.bf, 5.0, v=10.0, center=0.5)
    start = self.bf.curvature
    out = np.array([self.bf.update(frame(center=0.5), 4.0, True, 0.0) for _ in range(100)])
    assert self.bf.trust == 0.0
    assert abs(out[0]) < abs(start)
    assert abs(out[-1]) < 1e-6

  def test_curve_correction_keeps_some_smoothing(self):
    # Carnival fork: gentle curves at 40+ mph keep 0.25 s of smoothing; slow turns and sharp curves stay stock
    bf = Blendful()
    targets = iter([1e-3, -1e-3] * 50)
    bf._target = lambda *a: next(targets)
    cases = ((20.0, 0.002, 0.25),  # 45 mph, 0.8 m/s^2: gentle curve, smoothed
             (20.0, 0.0, 0.5),     # straight: stock 0.5 s
             (8.0, 0.02, 0.0),     # 18 mph, 1.3 m/s^2: slow turn, stock (no smoothing)
             (20.0, 0.005, 0.0))   # 45 mph, 2.0 m/s^2: sharp curve, stock (no smoothing)
    for v, k, tau in cases:
      bf.smooth = 0.0
      bf.update(frame(k=k), v, True, k)
      assert abs(abs(bf.smooth) - 1e-3 * DT_MDL / (DT_MDL + tau)) < 1e-9, (v, k)

  def test_lone_centre_line_assumes_a_narrow_lane(self):
    # Carnival fork: centered in a 3.0 m lane with only the left line visible, Blendful must not push toward the road edge
    push = drive(self.bf, 5.0, v=11.0, width=3.0, probs=(0.9, 0.05))
    assert self.bf.trust > 0.3
    assert np.abs(push).max() < 1e-3

  def test_measured_width_replaces_the_default(self):
    # both lines clear: the real width is learned and still used once the right line disappears
    drive(self.bf, 5.0, v=15.0, width=3.6)
    assert abs(self.bf.lane_width.x - 3.6) < 0.01
    push = drive(self.bf, 5.0, v=15.0, width=3.6, probs=(0.9, 0.05))
    assert np.abs(push).max() < 1e-3

  def test_highway_right_shift(self):
    # Carnival fork: at 50+ mph in a wide lane Blendful settles HIGHWAY_RIGHT_SHIFT right of centre (right = +)
    push = drive(self.bf, 5.0, v=23.0)
    assert push[-1] > 0.0
    shifted = drive(Blendful(), 5.0, v=23.0, center=-HIGHWAY_RIGHT_SHIFT)
    assert abs(shifted[-1]) < 2e-3  # already sitting right of centre by the shift: nothing left to add once the width is learned

  def test_highway_right_shift_eases_at_freeway_speed(self):
    # Carnival fork: full shift up to 60 mph, easing to HIGHWAY_SHIFT_FAST by 66 mph, with no step in between
    assert highway_right_shift(26.8, 3.3, 0.0) == HIGHWAY_RIGHT_SHIFT
    assert abs(highway_right_shift(29.5, 3.3, 0.0) - HIGHWAY_SHIFT_FAST) < 1e-9
    assert abs(highway_right_shift(33.0, 3.3, 0.0) - HIGHWAY_SHIFT_FAST) < 1e-9  # 74 mph
    shifts = [highway_right_shift(v, 3.3, 0.0) for v in np.arange(26.0, 31.0, 0.1)]
    assert np.all(np.diff(shifts) <= 1e-12) and np.abs(np.diff(shifts)).max() < 0.005

  def test_highway_right_shift_stays_off_elsewhere(self):
    assert highway_right_shift(25.0, 3.3, 0.0) == HIGHWAY_RIGHT_SHIFT
    for v, width, lat_accel in ((17.0, 3.3, 0.0),   # 38 mph
                                (25.0, 2.9, 0.0),   # narrow lane
                                (25.0, 3.3, 1.5)):  # firm curve
      assert highway_right_shift(v, width, lat_accel) == 0.0, (v, width, lat_accel)

  def test_left_floor_holds_off_a_clear_centre_line(self):
    # Carnival fork: 40 mph, van's left side 4 in from a clear left line, model planning to go further left.
    # Going-around must not silence the push back to the right (route 3a, 12 s beside the centre line at trust 0).
    v = 18.0
    drive(self.bf, 6.0, v=v, width=3.0)
    push = drive(self.bf, 4.0, v=v, width=3.0, center=0.45, plan=-0.8)
    assert self.bf.trust > 0.6
    assert push[-1] > 0.05  # + is right, away from the line

  def test_left_floor_only_above_30_mph_and_only_near_the_line(self):
    slow = Blendful()
    drive(slow, 6.0, v=11.0, width=3.0)
    drive(slow, 4.0, v=11.0, width=3.0, center=0.45, plan=-0.8)  # 25 mph: free to go around a parked car
    assert slow.trust < 0.05
    roomy = Blendful()
    drive(roomy, 6.0, v=18.0, width=3.6)
    drive(roomy, 4.0, v=18.0, width=3.6, plan=-0.8)  # 33 in from the line
    assert roomy.trust < 0.05

  def test_left_floor_never_pulls_toward_the_line(self):
    # van right of centre, model going around something on the left by moving right: yield exactly as before
    drive(self.bf, 6.0, v=18.0, width=3.0)
    push = drive(self.bf, 3.0, v=18.0, width=3.0, plan=0.8)
    assert self.bf.going_around
    assert self.bf.trust < 0.05
    assert abs(push[-1]) < 0.01

  def test_left_floor_needs_a_clear_line(self):
    faint = Blendful()
    drive(faint, 6.0, v=18.0, width=3.0, probs=(0.5, 0.5))
    drive(faint, 4.0, v=18.0, width=3.0, center=0.45, plan=-0.8, probs=(0.5, 0.5))
    assert faint.trust < 0.3

  def _edge_push(self, left, edge, std=0.1, probs=(0.95, 0.05), v=18.0, seconds=6.0):
    # straight road, left line `left` m and right road edge `edge` m from the camera (right = +)
    bf = Blendful()
    f = frame(center=1.5 - left, width=3.0, probs=probs)
    f['road_edges'] = np.zeros((1, 2, 33, 2))
    f['road_edges'][0, 0, :, 0], f['road_edges'][0, 1, :, 0] = -left - 3.0, edge
    f['road_edges_stds'] = np.full((1, 2, 33, 2), std)
    return np.array([bf.update(f, v, True, 0.0) for _ in range(int(seconds / DT_MDL))])[-1] * v ** 2

  def test_shares_a_narrow_road_without_a_right_line(self):
    # Carnival fork: 40 mph, 2.8 m from the centre line to the road edge
    assert self._edge_push(1.3, 1.5) > 0.0             # nearer the line than the edge: still pushed right
    assert abs(self._edge_push(1.4, 1.4)) < 1e-3       # in the middle: nothing to add
    assert self._edge_push(1.45, 1.35) < 0.0           # nearer the edge: eased back left
    assert self._edge_push(1.45, 1.35, std=0.9) > 0.0  # edge not seen clearly: as before

  def test_road_edge_never_brings_the_van_close_to_the_centre_line(self):
    assert abs(self._edge_push(EDGE_MIN_HALF, 0.9)) < 1e-3
    assert self._edge_push(EDGE_MIN_HALF - 0.1, 0.9) > 0.0  # even with the edge right there

  def test_road_edge_changes_nothing_with_room_or_a_right_line(self):
    for left, edge, probs in ((1.2, 3.0, (0.95, 0.05)),   # wide shoulder
                              (1.4, 1.2, (0.95, 0.95))):  # right line clear
      # tolerance: the line filters start from zero, so the right line takes a moment to count as clear
      assert abs(self._edge_push(left, edge, probs=probs) - self._edge_push(left, edge, std=9.0, probs=probs)) < 1e-4

  def _settled(self, room, std=0.1, probs=(0.95, 0.95), v=24.0, offset=0.0):
    # 3.4 m lane, road edge `room` m beyond the right line, van `offset` m right of the lane centre: push after 12 s
    bf = Blendful()
    f = frame(center=-offset, width=3.4, probs=probs)
    f['road_edges'] = np.zeros((1, 2, 33, 2))
    f['road_edges'][0, 0, :, 0], f['road_edges'][0, 1, :, 0] = -5.0 - offset, 1.7 - offset + room
    f['road_edges_stds'] = np.full((1, 2, 33, 2), std)
    return np.array([bf.update(f, v, True, 0.0) for _ in range(int(12 / DT_MDL))])[-1] * v ** 2

  def test_shoulder_shift_aims_further_right(self):
    # Carnival fork: 54 mph with a shoulder: settles HIGHWAY_RIGHT_SHIFT + the shoulder shift right of centre.
    # The shoulder shift is switched off (0.0 m); this keeps the rule itself tested at 0.20 m.
    saved = blendful.SHOULDER_SHIFT
    blendful.SHOULDER_SHIFT = 0.20
    try:
      assert abs(self._settled(1.5, offset=HIGHWAY_RIGHT_SHIFT + 0.20)) < 2e-3
      assert self._settled(1.5, offset=HIGHWAY_RIGHT_SHIFT) > 5e-3
    finally:
      blendful.SHOULDER_SHIFT = saved

  def test_shoulder_shift_is_switched_off(self):
    # with a wide shoulder the van still settles on the highway shift alone
    assert SHOULDER_SHIFT == 0.0
    assert abs(self._settled(1.5, offset=HIGHWAY_RIGHT_SHIFT)) < 2e-3

  def test_shoulder_shift_needs_room_and_a_clear_edge(self):
    for kw in ({'room': 0.2}, {'room': 1.5, 'std': 0.9}):
      assert abs(self._settled(offset=HIGHWAY_RIGHT_SHIFT, **kw)) < 2e-3, kw

  def test_shoulder_shift_stays_off_elsewhere(self):
    assert shoulder_shift(24.0, 3.3, 0.0, 1.0) == SHOULDER_SHIFT
    assert shoulder_shift(24.0, 2.95, 0.0, 1.0) == SHOULDER_SHIFT  # a shoulder makes up for a slightly narrow lane
    for v, width, lat_accel in ((17.0, 3.3, 0.0),   # 38 mph
                                (29.6, 3.3, 0.0),   # 66 mph
                                (24.0, 2.7, 0.0),   # narrow lane
                                (24.0, 3.3, 1.5)):  # firm curve
      assert shoulder_shift(v, width, lat_accel, 1.0) == 0.0, (v, width, lat_accel)
