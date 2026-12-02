"""Deterministic peripheral doubles for host-side contract tests."""


def has_odd_parity(word):
    return (bin(word).count("1") % 2) == 1


class MockArinc429Peripheral:
    def __init__(self, capacity=2):
        self.capacity = capacity
        self.transmitted = []
        self.received = []

    def transmit(self, word):
        if not has_odd_parity(word):
            return False
        if len(self.transmitted) >= self.capacity:
            return False
        self.transmitted.append(word)
        return True

    def inject_receive(self, word):
        if not has_odd_parity(word):
            return False
        self.received.append(word)
        return True

    def receive(self):
        if not self.received:
            return None
        return self.received.pop(0)


class MockSerialPeripheral:
    def __init__(self, capacity):
        self.capacity = capacity
        self.rx = bytearray()
        self.tx = bytearray()
        self.overruns = 0

    def write(self, data):
        if len(self.tx) + len(data) > self.capacity:
            self.overruns += 1
            return False
        self.tx.extend(data)
        return True

    def inject_rx(self, data):
        if len(self.rx) + len(data) > self.capacity:
            self.overruns += 1
            return False
        self.rx.extend(data)
        return True

    def read(self, count):
        count = min(max(count, 0), len(self.rx))
        data = bytes(self.rx[:count])
        del self.rx[:count]
        return data
