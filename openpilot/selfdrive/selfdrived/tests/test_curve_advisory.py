import unittest
from types import SimpleNamespace
from unittest.mock import patch

from openpilot.selfdrive.selfdrived.selfdrived import (
  CURVE_ADVISORY_CONFIRM_FRAMES, CURVE_LOOKAHEAD, SelfdriveD, curve_advisory_needed,
)


def forecast(yaw_rate):
  return SimpleNamespace(orientationRate=SimpleNamespace(z=[yaw_rate] * 33),
                         velocity=SimpleNamespace(x=[20.] * 33))


class ModelSubscriber(dict):
  updated = {"modelV2": True}
  valid = True

  def all_checks(self, services):
    assert services == ["modelV2"]
    return self.valid


class TestCurveAdvisory(unittest.TestCase):
  def test_speed_bends_and_invalid_predictions(self):
    for yaw_rate in (-0.15, 0.15):
      self.assertTrue(curve_advisory_needed(forecast(yaw_rate), 20.))
      self.assertFalse(curve_advisory_needed(forecast(yaw_rate), 12.))
    self.assertFalse(curve_advisory_needed(forecast(0.), 20.))
    model = forecast(0.)
    model.orientationRate.z[CURVE_LOOKAHEAD[2]] = 2.
    self.assertFalse(curve_advisory_needed(model, 20.))
    model = forecast(0.15)
    model.velocity.x[CURVE_LOOKAHEAD[-1]] = float("nan")
    self.assertFalse(curve_advisory_needed(model, 20.))
    model.velocity.x = []
    self.assertFalse(curve_advisory_needed(model, 20.))

  def test_advisory_requires_confirmation_and_valid_inputs(self):
    sd = SelfdriveD.__new__(SelfdriveD)
    sd.initialized = sd.car_state_received = True
    sd.CP = SimpleNamespace(passive=False)
    sd.sm = ModelSubscriber(modelV2=forecast(0.15))
    sd.curve_advisory_frames = 0
    cs = SimpleNamespace(canValid=True, brakePressed=False, vEgo=20., cruiseState=SimpleNamespace(enabled=True))

    with patch("openpilot.selfdrive.selfdrived.selfdrived.crv_uses_factory_cruise", return_value=True):
      for _ in range(CURVE_ADVISORY_CONFIRM_FRAMES - 1):
        self.assertFalse(sd.update_curve_advisory(cs))
      self.assertTrue(sd.update_curve_advisory(cs))
      cs.brakePressed = True
      self.assertFalse(sd.update_curve_advisory(cs))
      cs.brakePressed = False
      sd.curve_advisory_frames = CURVE_ADVISORY_CONFIRM_FRAMES
      sd.sm.valid = False
      self.assertFalse(sd.update_curve_advisory(cs))
