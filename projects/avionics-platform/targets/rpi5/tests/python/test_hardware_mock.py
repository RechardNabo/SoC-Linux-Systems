from mock_hardware import MockDriverDevice

def test_mock_driver_records_supported_bounded_requests():
    device = MockDriverDevice()
    assert device.ioctl(1, b"")
    assert device.ioctl(4, bytes(64))
    assert len(device.requests) == 2

def test_mock_driver_rejects_bad_command_and_oversize_without_commit():
    device = MockDriverDevice()
    assert not device.ioctl(0, b"x")
    assert not device.ioctl(1, bytes(65))
    assert device.requests == []
