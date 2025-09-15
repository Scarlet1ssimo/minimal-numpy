import numpy as np

def benchmark():
    import time

    size = 1000000
    repetition = 50
    warm_up = 10
    a = np.random.rand(size)
    b = np.random.rand(size)

    for _ in range(warm_up):
        c = a + b
    start = time.time()
    for _ in range(repetition):
        c = a + b
    end = time.time()
    print(f"Time for adding two vectors of size {size}: {end - start:.4f} seconds")

    for _ in range(warm_up):
        d = a - b
    start = time.time()
    for _ in range(repetition):
        d = a - b
    end = time.time()
    print(f"Time for subtracting two vectors of size {size}: {end - start:.4f} seconds")

benchmark()