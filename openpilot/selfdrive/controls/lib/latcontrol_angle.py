import math
from collections import deque

import numpy as np

from openpilot.cereal import log
from openpilot.common.params import Params
from openpilot.selfdrive.controls.lib.latcontrol import LatControl

# TODO This is speed dependent
STEER_ANGLE_SATURATION_THRESHOLD = 2.5  # Degrees

# Carnival fork: steering trim. The wheel does not always settle on the angle that was asked for. On straight roads it
# sat a steady 0.3-0.6 deg left of the request for whole drives (routes 35, 38, 3a) and near zero on others. Nothing
# corrected that, so the van rode about 5 in further left for each 0.5 deg (129 logged minutes, 30+ mph) until the
# model's own position error made up the difference: 1-8 in from the centre line on roads with no right line.
# The trim slowly adds the steady part of (asked - measured) back onto the request. It only learns while the request
# is steady, the driver is not steering and the speed is above 25 mph, and it can never add more than TRIM_MAX.
# It follows the Blendful toggle, so switching Blendful off on the screen also switches this off (read at each start).
TRIM_CARS = ("KIA_CARNIVAL_4TH_GEN",)
# Raised from 0.8 on 2027-01-01: on the Jan 1 freeway drive (route 4d) the wheel sat 0.64 deg from what was sent and the
# trim touched the 0.8 cap 1.4% of the time.
TRIM_MAX = 1.2        # deg at the steering wheel
TRIM_TAU = 2.0        # s
TRIM_DEADZONE = 0.1   # deg, leaves sensor noise alone
TRIM_ERR_CLIP = 0.5   # deg, one sample cannot pull harder than this
TRIM_MIN_SPEED = 11.  # m/s
TRIM_MAX_ANGLE = 4.   # deg, straights and gentle curves only
TRIM_STEADY = 0.3     # deg the request may have moved over the delay window
TRIM_DELAY = 0.3      # s, compare the wheel with what was asked this long ago
TRIM_HANDS_OFF = 1.0  # s since the driver last steered


class LatControlAngle(LatControl):
  def __init__(self, CP, CP_SP, CI, dt):
    super().__init__(CP, CP_SP, CI, dt)
    self.sat_check_min_speed = 5.
    self.use_steer_limited_by_safety = CP.brand in ("tesla", "hyundai")
    self.dt = dt
    self.trim_enabled = CP.carFingerprint in TRIM_CARS and Params().get_bool("Blendful")
    self.trim = 0.0
    self.asked = deque(maxlen=max(1, round(TRIM_DELAY / dt)))
    self.since_pressed = 0.0

  def _update_trim(self, active, CS, angle_steers_des):
    self.since_pressed = 0.0 if CS.steeringPressed else self.since_pressed + self.dt
    if not active:
      self.asked.clear()  # the trim itself is kept: the offset outlasts a disengagement
      return
    if len(self.asked) == self.asked.maxlen:
      asked = self.asked[0]
      err = asked - CS.steeringAngleDeg
      steady = abs(angle_steers_des - asked) < TRIM_STEADY and abs(angle_steers_des) < TRIM_MAX_ANGLE
      if steady and CS.vEgo > TRIM_MIN_SPEED and self.since_pressed > TRIM_HANDS_OFF and abs(err) > TRIM_DEADZONE:
        self.trim += float(np.clip(err, -TRIM_ERR_CLIP, TRIM_ERR_CLIP)) * self.dt / TRIM_TAU
        self.trim = float(np.clip(self.trim, -TRIM_MAX, TRIM_MAX))
    self.asked.append(angle_steers_des)

  def update(self, active, CS, VM, params, steer_limited_by_safety, desired_curvature, calibrated_pose, curvature_limited, lat_delay):
    angle_log = log.ControlsState.LateralAngleState.new_message()

    if not active:
      angle_log.active = False
      angle_steers_des = float(CS.steeringAngleDeg)
      if self.trim_enabled:
        self._update_trim(False, CS, angle_steers_des)
    else:
      angle_log.active = True
      angle_steers_des = math.degrees(VM.get_steer_from_curvature(-desired_curvature, CS.vEgo, params.roll))
      angle_steers_des += params.angleOffsetDeg
      if self.trim_enabled:
        self._update_trim(True, CS, angle_steers_des)
        angle_steers_des += self.trim

    if self.use_steer_limited_by_safety:
      # these cars' carcontrollers calculate max lateral accel and jerk, so we can rely on carOutput for saturation
      angle_control_saturated = steer_limited_by_safety
    else:
      # for cars which use a method of limiting torque such as a torque signal (Nissan and Toyota)
      # or relying on EPS (Ford Q3), carOutput does not capture maxing out torque  # TODO: this can be improved
      angle_control_saturated = abs(angle_steers_des - CS.steeringAngleDeg) > STEER_ANGLE_SATURATION_THRESHOLD
    angle_log.saturated = bool(self._check_saturation(angle_control_saturated, CS, False, curvature_limited))
    angle_log.steeringAngleDeg = float(CS.steeringAngleDeg)
    angle_log.steeringAngleDesiredDeg = angle_steers_des
    return 0, float(angle_steers_des), angle_log
