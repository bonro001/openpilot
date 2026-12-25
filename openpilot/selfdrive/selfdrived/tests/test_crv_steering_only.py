import unittest
from types import SimpleNamespace

from opendbc.car.honda.values import HondaSafetyFlags
from opendbc.car.structs import car
from openpilot.cereal import log
from openpilot.selfdrive.selfdrived.events import Events
from openpilot.selfdrive.selfdrived.selfdrived import EventName, SelfdriveD


class TestCrvSteeringOnly(unittest.TestCase):
  def setUp(self):
    self.sd = SelfdriveD.__new__(SelfdriveD)
    self.sd.crv_steering_only_available = True
    self.sd.steering_only = False
    self.sd.steering_only_requested_frame = None
    self.sd.enabled = False
    self.sd.initialized = True
    self.sd.CP = car.CarParams.new_message(minSteerSpeed=5.4)
    self.sd.events = Events()
    self.sd.state_machine = SimpleNamespace(current_alert_types=[])
    self.panda = log.PandaState.new_message(safetyModel="hondaNidec", safetyParam=int(HondaSafetyFlags.NIDEC_CRV_STEERING_ONLY))
    self.driver_monitor = log.DriverMonitoringState.new_message()

    self.sd.sm = type("SubMaster", (dict,), {"frame": 42, "all_checks": lambda self, _: True})(
      pandaStates=[self.panda], driverMonitoringState=self.driver_monitor)

    self.cs = car.CarState.new_message(canValid=True, vEgo=18, gearShifter="drive")
    self.cs.cruiseState.available = True

  def press_lkas(self):
    self.cs.buttonEvents = [{"type": "lkas", "pressed": True}]
    self.sd.update_crv_steering_only(self.cs)
    self.cs.buttonEvents = []

  def enable_steering_only(self):
    self.press_lkas()
    self.assertFalse(self.sd.steering_only)
    self.panda.controlsAllowedLateral = True
    self.sd.update_crv_steering_only(self.cs)
    self.assertTrue(self.sd.steering_only)
    self.assertFalse(self.sd.enabled)
    self.sd.events.clear()

  def test_lkas_toggle(self):
    self.enable_steering_only()
    self.press_lkas()
    self.assertFalse(self.sd.steering_only)

  def test_lost_panda_permission(self):
    self.enable_steering_only()
    self.panda.controlsAllowedLateral = False
    self.sd.update_crv_steering_only(self.cs)
    self.assertFalse(self.sd.steering_only)

  def test_driver_monitoring_disengages(self):
    self.enable_steering_only()
    self.driver_monitor.alertLevel = "three"
    self.sd.update_crv_steering_only(self.cs)
    self.assertFalse(self.sd.steering_only)

  def test_brake_disengages(self):
    self.enable_steering_only()
    self.cs.brakePressed = True
    self.sd.update_crv_steering_only(self.cs)
    self.assertFalse(self.sd.steering_only)

  def test_cruise_speed_floor_does_not_block_lkas(self):
    self.sd.events.add(EventName.belowEngageSpeed)
    self.sd.events.add(EventName.speedTooLow)
    self.enable_steering_only()

  def test_invalid_can_cannot_enable(self):
    self.cs.canValid = False
    self.panda.controlsAllowedLateral = True
    self.press_lkas()
    self.assertFalse(self.sd.steering_only)
