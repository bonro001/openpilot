import unittest
from types import SimpleNamespace

from opendbc.car.honda.values import HondaSafetyFlags
from opendbc.car.structs import car
from openpilot.cereal import log
from openpilot.cereal.messaging import SubMaster
from openpilot.selfdrive.selfdrived.alertmanager import AlertManager
from openpilot.selfdrive.selfdrived.events import Events, ET
from openpilot.selfdrive.selfdrived.selfdrived import EventName, SelfdriveD


class TestCrvSteeringOnly(unittest.TestCase):
  def setUp(self):
    self.sd = SelfdriveD.__new__(SelfdriveD)
    self.sd.crv_steering_only_available = True
    self.sd.steering_only = False
    self.sd.steering_only_active = False
    self.sd.steering_only_requested_frame = None
    self.sd.enabled = False
    self.sd.initialized = True
    self.sd.car_state_received = True
    self.sd.CP = car.CarParams.new_message(minSteerSpeed=5.4)
    self.sd.events = Events()
    self.sd.state_machine = SimpleNamespace(current_alert_types=[])
    self.panda = log.PandaState.new_message(safetyModel="hondaNidec", safetyParam=int(HondaSafetyFlags.NIDEC_CRV_STEERING_ONLY))
    self.driver_monitor = log.DriverMonitoringState.new_message()

    self.sd.sm = SubMaster.__new__(SubMaster)
    self.sd.sm.frame = 42
    self.sd.sm.data = {"pandaStates": [self.panda], "driverMonitoringState": self.driver_monitor}
    self.sd.sm.services = list(self.sd.sm.data)
    self.sd.sm.ignore_alive = []
    self.sd.sm.ignore_average_freq = []
    self.sd.sm.ignore_valid = []
    self.sd.sm.alive = dict.fromkeys(self.sd.sm.services, True)
    self.sd.sm.freq_ok = self.sd.sm.alive.copy()
    self.sd.sm.valid = self.sd.sm.alive.copy()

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
    self.assertFalse(self.sd.steering_only_active)
    self.panda.controlsAllowedRESERVED2 = True
    self.sd.update_crv_steering_only(self.cs)
    self.assertTrue(self.sd.steering_only_active)
    self.assertFalse(self.sd.enabled)
    self.sd.events.clear()

  def test_missing_panda_acknowledgement_never_activates(self):
    self.panda.controlsAllowedLateral = True
    self.press_lkas()
    self.assertTrue(self.sd.steering_only)
    self.assertFalse(self.sd.steering_only_active)
    self.sd.sm.frame += 50
    self.sd.update_crv_steering_only(self.cs)
    self.assertFalse(self.sd.steering_only)
    self.assertFalse(self.sd.steering_only_active)

  def test_lost_panda_acknowledgement_disengages(self):
    self.enable_steering_only()
    self.panda.controlsAllowedRESERVED2 = False
    self.sd.update_crv_steering_only(self.cs)
    self.assertFalse(self.sd.steering_only)
    self.assertFalse(self.sd.steering_only_active)

  def test_factory_cruise_does_not_gate_steering_only(self):
    self.sd.CP.carFingerprint = "HONDA_CRV"
    self.cs.cruiseState.enabled = True
    self.enable_steering_only()
    self.cs.cruiseState.enabled = False
    self.sd.update_crv_steering_only(self.cs)
    self.assertTrue(self.sd.steering_only_active)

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

  def test_missing_car_state_disengages(self):
    self.enable_steering_only()
    self.sd.car_state_received = False
    self.sd.update_crv_steering_only(self.cs)
    self.assertFalse(self.sd.steering_only)

  def test_cruise_alerts_do_not_replace_steering_only_disengagement(self):
    self.sd.events.add(EventName.cruiseDisabled)
    self.sd.events.add(EventName.speedTooLow)
    self.sd.events.add(EventName.buttonCancel)
    self.sd.state_machine.current_alert_types = [ET.IMMEDIATE_DISABLE, ET.USER_DISABLE]
    self.sd.state_machine.soft_disable_timer = 0
    self.sd.personality = log.LongitudinalPersonality.standard
    self.sd.is_metric = False
    self.sd.AM = AlertManager()
    self.sd.update_alerts(self.cs, steering_only=True)
    self.assertEqual(self.sd.AM.current_alert.alert_type, "buttonCancel/userDisable")

    self.sd.events.add(EventName.steerUnavailable)
    self.sd.update_alerts(self.cs, steering_only=True)
    self.assertEqual(self.sd.AM.current_alert.alert_type, "steerUnavailable/immediateDisable")

  def test_regular_cruise_disengagement_keeps_cruise_alert(self):
    self.sd.events.add(EventName.cruiseDisabled)
    self.sd.state_machine.current_alert_types = [ET.IMMEDIATE_DISABLE]
    self.sd.state_machine.soft_disable_timer = 0
    self.sd.personality = log.LongitudinalPersonality.standard
    self.sd.is_metric = False
    self.sd.AM = AlertManager()
    self.sd.update_alerts(self.cs)
    self.assertEqual(self.sd.AM.current_alert.alert_type, "cruiseDisabled/immediateDisable")
