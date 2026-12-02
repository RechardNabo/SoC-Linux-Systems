class MockBootMemory:
    def __init__(self, ram_start, ram_size):
        self.ram_start = ram_start
        self.ram_end = ram_start + ram_size
        self.entry = None
        self.image = None

    def load(self, address, image, entry):
        end = address + len(image)
        if not image or address % 4 or entry % 4:
            return False
        if address < self.ram_start or end > self.ram_end:
            return False
        if not address <= entry < end:
            return False
        self.image, self.entry = bytes(image), entry
        return True
