from mock_hardware import MockArinc429Peripheral, MockSerialPeripheral


def test_arinc_mock_rejects_bad_parity_and_obeys_fifo_capacity():
    device = MockArinc429Peripheral(capacity=1)
    valid_word = 0x80000000

    assert device.transmit(valid_word)
    assert not device.transmit(valid_word)
    assert not device.inject_receive(0)
    assert device.inject_receive(valid_word)
    assert device.receive() == valid_word
    assert device.receive() is None


def test_serial_mock_exposes_rx_and_tx_overrun_behavior():
    device = MockSerialPeripheral(capacity=3)

    assert device.write(b"tx")
    assert not device.write(b"full")
    assert device.inject_rx(b"abc")
    assert not device.inject_rx(b"d")
    assert device.read(2) == b"ab"
    assert device.read(2) == b"c"
    assert device.overruns == 2
