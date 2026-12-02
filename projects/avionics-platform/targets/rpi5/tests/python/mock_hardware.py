class MockDriverDevice:
    MAX_PAYLOAD = 64

    def __init__(self):
        self.requests = []

    def ioctl(self, command, payload):
        if command not in (1, 2, 3, 4) or len(payload) > self.MAX_PAYLOAD:
            return False
        self.requests.append((command, bytes(payload)))
        return True
