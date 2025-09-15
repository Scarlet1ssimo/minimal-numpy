# test.py
import minimal_numpy

print("Testing Minimal Numpy C Extension")

# 创建 Vector 对象
# __init__ 函数 (Vector_init) 会被调用
v1 = minimal_numpy.Vector([10.0, 20.0, 30.0])
v2 = minimal_numpy.Vector([1.5, 2.5, 3.5])

# __repr__ 函数 (Vector_repr) 会被调用
print("v1:", v1)
print("v2:", v2)
print("-" * 20)

# 执行加法
# Number protocol (Vector_add) 会被调用
v_add = v1 + v2
print("v1 + v2 =", v_add)

# 执行减法
# Number protocol (Vector_subtract) 会被调用
v_sub = v1 - v2
print("v1 - v2 =", v_sub)

# 测试类型错误
try:
    v1 + [1, 2, 3]
except TypeError as e:
    print("\nSuccessfully caught a TypeError:", e)
    

def benchmark(construct):
    import time
    import numpy as np

    size = 1000000
    repetition = 50
    warm_up = 10
    a = construct(np.random.rand(size).tolist())
    b = construct(np.random.rand(size).tolist())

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

benchmark(minimal_numpy.Vector)