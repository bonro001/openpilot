import unittest
from types import SimpleNamespace

from opendbc.car.structs import car
from openpilot.cereal import log
from openpilot.selfdrive.selfdrived.events import Events, ET
from openpilot.selfdrive.selfdrived.selfdrived import EventName, SelfdriveD


class TestTurnAlertMute(unittest.TestCase):
  def publish(self, event, kind, *, can_valid=True, steering=False, brake=False, torque=0, crv_mads=True):
    events = Events()
    events.add(event)
    alert, = events.create_alerts([kind])
    self.assertNotEqual(alert.audible_alert, log.SelfdriveState.AudibleAlert.none)

    sd = SelfdriveD.__new__(SelfdriveD)
    sd.enabled = False
    sd.active = False
    sd.crv_steering_only_available = crv_mads
    sd.steering_only = crv_mads
    sd.steering_only_active = crv_mads
    sd.state_machine = SimpleNamespace(state=log.SelfdriveState.OpenpilotState.disabled)
    sd.events = events
    sd.events_prev = events.names.copy()
    sd.sm = SimpleNamespace(frame=1)
    sd.AM = SimpleNamespace(current_alert=alert)
    sd.personality = log.LongitudinalPersonality.standard
    messages = []
    sd.pm = SimpleNamespace(send=lambda _, msg: messages.append(msg))
    cs = car.CarState.new_message(canValid=can_valid, steeringPressed=steering, brakePressed=brake, steeringTorque=torque)

    sd.publish_selfdriveState(cs)
    msg, = messages
    published = msg.selfdriveState
    self.assertEqual(published.alertText1, alert.alert_text_1)
    self.assertEqual(published.alertText2, alert.alert_text_2)
    self.assertEqual(published.alertType, alert.alert_type)
    self.assertEqual(published.alertHudVisual, alert.visual_alert)
    return published.alertSound, alert.audible_alert

  def test_valid_input_mutes_turn_warning(self):
    for steering, brake in ((True, False), (False, True), (True, True)):
      with self.subTest(steering=steering, brake=brake):
        sound, _ = self.publish(EventName.steerSaturated, ET.WARNING, steering=steering, brake=brake)
        self.assertEqual(sound, log.SelfdriveState.AudibleAlert.none)

  def test_turn_warning_stays_audible_without_valid_input(self):
    for valid, steering, brake in ((True, False, False), (False, True, False), (False, False, True)):
      with self.subTest(valid=valid, steering=steering, brake=brake):
        sound, original = self.publish(EventName.steerSaturated, ET.WARNING, can_valid=valid, steering=steering, brake=brake)
        self.assertEqual(sound, original)

  def test_other_alerts_stay_audible(self):
    for event, kind in ((EventName.fcw, ET.PERMANENT), (EventName.driverUnresponsive3, ET.PERMANENT),
                        (EventName.steerUnavailable, ET.IMMEDIATE_DISABLE),
                        (EventName.buttonCancel, ET.USER_DISABLE)):
      with self.subTest(event=event):
        sound, original = self.publish(event, kind, steering=True, brake=True)
        self.assertEqual(sound, original)

  def test_crv_mads_mutes_for_driver_torque_below_standard_override_threshold(self):
    for torque in (-770, 770):
      with self.subTest(torque=torque):
        sound, _ = self.publish(EventName.steerSaturated, ET.WARNING, torque=torque)
        self.assertEqual(sound, log.SelfdriveState.AudibleAlert.none)

  def test_lower_torque_threshold_requires_valid_crv_mads(self):
    for valid, torque, crv_mads in ((True, 94, True), (False, -770, True), (True, -770, False)):
      with self.subTest(valid=valid, torque=torque, crv_mads=crv_mads):
        sound, original = self.publish(EventName.steerSaturated, ET.WARNING, can_valid=valid, torque=torque, crv_mads=crv_mads)
        self.assertEqual(sound, original)
