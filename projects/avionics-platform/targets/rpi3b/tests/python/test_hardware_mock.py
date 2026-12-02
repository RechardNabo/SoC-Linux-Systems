from mock_hardware import MockBootMap

def test_boot_map_accepts_safe_layout():
    boot = MockBootMap()
    assert boot.configure(image=(0x80000, 0x10000), stack=(0x90000, 0x1000))
    assert boot.image == (0x80000, 0x10000)

def test_boot_map_rejects_overlap_without_replacing_current_map():
    boot = MockBootMap()
    assert boot.configure(image=(0x80000, 0x10000), stack=(0x90000, 0x1000))
    assert not boot.configure(image=(0x80000, 0x10000), stack=(0x88000, 0x1000))
    assert boot.stack == (0x90000, 0x1000)
