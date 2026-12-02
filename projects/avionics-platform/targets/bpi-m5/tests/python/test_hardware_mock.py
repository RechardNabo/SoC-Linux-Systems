from mock_hardware import MockBootMemory

def test_bootloader_accepts_safe_image_and_entry():
    memory = MockBootMemory(0x40000000, 0x10000000)
    assert memory.load(0x41000000, b"firmware", 0x41000000)
    assert memory.entry == 0x41000000

def test_bootloader_rejects_outside_ram_without_running_image():
    memory = MockBootMemory(0x40000000, 0x10000000)
    assert not memory.load(0x3FFFF000, b"firmware", 0x3FFFF000)
    assert memory.entry is None
