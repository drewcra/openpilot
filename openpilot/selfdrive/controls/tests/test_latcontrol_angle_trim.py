import numpy as np

from openpilot.cereal import log
from opendbc.car.structs import car
from opendbc.car.car_helpers import interfaces
from opendbc.car.hyundai.values import CAR as HYUNDAI
from opendbc.car.nissan.values import CAR as NISSAN
from opendbc.car.vehicle_model import VehicleModel
from openpilot.common.realtime import DT_CTRL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.car.helpers import convert_to_capnp
from openpilot.selfdrive.controls.lib.latcontrol_angle import LatControlAngle, TRIM_MAX, TRIM_DEADZONE
from openpilot.selfdrive.locationd.helpers import Pose
from openpilot.common.mock.generators import generate_deviceMotion
from openpilot.sunnypilot.selfdrive.car import interfaces as sunnypilot_interfaces


def make(car_name):
  CarInterface = interfaces[car_name]
  CP = CarInterface.get_non_essential_params(car_name)
  CP_SP = CarInterface.get_non_essential_params_sp(CP, car_name)
  CI = CarInterface(CP, CP_SP)
  sunnypilot_interfaces.setup_interfaces(CI)
  CP_SP = convert_to_capnp(CP_SP)
  return LatControlAngle(CP.as_reader(), CP_SP.as_reader(), CI, DT_CTRL), VehicleModel(CP)


def run(lac, VM, seconds, offset=0.0, slack=0.0, v=20.0, pressed=False, active=True, curvature=0.0, wheel=0.0):
  """The wheel follows what is sent, less a steady offset, with optional slack. Returns sent angles, wheel angles."""
  params = log.VehicleParameters.new_message()
  pose = Pose.from_device_motion(generate_deviceMotion().deviceMotion)
  sent, wheels = [], []
  for _ in range(int(seconds / DT_CTRL)):
    CS = car.CarState.new_message()
    CS.vEgo = v
    CS.steeringPressed = pressed
    CS.steeringAngleDeg = float(wheel)
    _, out, _ = lac.update(active, CS, VM, params, False, curvature, pose, False, 0.3)
    target = out + offset
    if abs(target - wheel) > slack:
      wheel = float(target - np.sign(target - wheel) * slack)
    sent.append(out)
    wheels.append(wheel)
  return np.array(sent), np.array(wheels)


class TestAngleTrim(OpenpilotTestCase):
  def setup_method(self):
    self.lac, self.VM = make(HYUNDAI.KIA_CARNIVAL_4TH_GEN)
    self.lac.trim_enabled = True

  def test_learns_a_steady_offset(self):
    # wheel sits 0.5 deg left (+) of what is sent, as on route 3a: the trim must bring it back to what was asked (0)
    _, wheels = run(self.lac, self.VM, 20.0, offset=0.5)
    assert abs(self.lac.trim + 0.5) < TRIM_DEADZONE + 0.02
    assert abs(wheels[-1]) < TRIM_DEADZONE + 0.02
    assert np.abs(np.diff(wheels)).max() < 0.5 * DT_CTRL / 2.0 + 1e-6  # never faster than 0.25 deg/s

  def test_no_offset_no_trim(self):
    sent, _ = run(self.lac, self.VM, 20.0)
    assert self.lac.trim == 0.0
    assert np.abs(sent).max() < 1e-6

  def test_is_capped(self):
    run(self.lac, self.VM, 60.0, offset=3.0)
    assert abs(self.lac.trim) <= TRIM_MAX + 1e-9
    run(self.lac, self.VM, 60.0, offset=-3.0)
    assert abs(self.lac.trim) <= TRIM_MAX + 1e-9

  def test_does_not_learn_from_the_driver_slow_speed_or_turns(self):
    run(self.lac, self.VM, 10.0, offset=0.5, pressed=True)
    assert self.lac.trim == 0.0
    run(self.lac, self.VM, 10.0, offset=0.5, v=9.0)
    assert self.lac.trim == 0.0
    run(self.lac, self.VM, 10.0, offset=0.5, curvature=0.01)  # about 25 deg at the wheel
    assert self.lac.trim == 0.0
    run(self.lac, self.VM, 10.0, offset=0.5, active=False)
    assert self.lac.trim == 0.0

  def test_waits_after_the_driver_lets_go(self):
    run(self.lac, self.VM, 1.0, offset=0.5, pressed=True)
    run(self.lac, self.VM, 0.9, offset=0.5)
    assert self.lac.trim == 0.0
    run(self.lac, self.VM, 2.0, offset=0.5)
    assert self.lac.trim < 0.0

  def test_kept_through_a_disengagement(self):
    run(self.lac, self.VM, 20.0, offset=0.5)
    trim = self.lac.trim
    run(self.lac, self.VM, 5.0, offset=0.5, active=False, wheel=0.3)
    assert self.lac.trim == trim

  def test_settles_with_slack_in_the_steering(self):
    # 0.25 deg of slack either side plus the offset: must settle, not hunt
    _, wheels = run(self.lac, self.VM, 40.0, offset=0.3, slack=0.25)
    assert np.ptp(wheels[-1500:]) < 0.02
    assert abs(wheels[-1]) < TRIM_DEADZONE + 0.02

  def test_switched_off_changes_nothing(self):
    self.lac.trim_enabled = False
    sent, _ = run(self.lac, self.VM, 20.0, offset=0.5)
    assert self.lac.trim == 0.0 and np.abs(sent).max() < 1e-6

  def test_other_cars_untouched(self):
    lac, VM = make(NISSAN.NISSAN_LEAF)
    assert not lac.trim_enabled
    sent, _ = run(lac, VM, 20.0, offset=0.5)
    assert np.abs(sent).max() < 1e-6
