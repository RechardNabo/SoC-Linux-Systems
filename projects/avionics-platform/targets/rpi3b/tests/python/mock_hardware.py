class MockBootMap:
    def __init__(self):
        self.image = None
        self.stack = None

    def configure(self, image, stack):
        image_start, image_size = image
        stack_start, stack_size = stack
        image_end = image_start + image_size
        stack_end = stack_start + stack_size
        if image_size <= 0 or stack_size <= 0:
            return False
        if image_start % 4 or stack_start % 16:
            return False
        if image_end >= 2**64 or stack_end >= 2**64:
            return False
        if not (image_end <= stack_start or stack_end <= image_start):
            return False
        self.image, self.stack = image, stack
        return True
