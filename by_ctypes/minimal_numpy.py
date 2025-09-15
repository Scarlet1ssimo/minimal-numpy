# minimal_numpy.py
import ctypes

# --- 1. 加载我们编译的 C 共享库 ---
# 注意：根据你的操作系统和文件位置，可能需要调整路径
# 在 Linux/macOS 上
lib = ctypes.CDLL('./minimal_numpy.so') 
# 在 Windows 上
# lib = ctypes.CDLL('./libvector_ops.dll')


# --- 2. 定义 C 函数的原型 (非常重要的好习惯！) ---
# 这告诉 ctypes 每个 C 函数的参数类型和返回类型，避免潜在的错误
# ctypes.POINTER(ctypes.c_double) 表示 double* 类型
# ctypes.c_int 表示 int 类型

lib.add_vectors.argtypes = [ctypes.POINTER(ctypes.c_double), 
                          ctypes.POINTER(ctypes.c_double), 
                          ctypes.POINTER(ctypes.c_double), 
                          ctypes.c_int]
lib.add_vectors.restype = None  # C 函数返回 void

lib.subtract_vectors.argtypes = [ctypes.POINTER(ctypes.c_double), 
                               ctypes.POINTER(ctypes.c_double), 
                               ctypes.POINTER(ctypes.c_double), 
                               ctypes.c_int]
lib.subtract_vectors.restype = None


# --- 3. 创建我们的 Python Vector 类 ---
class Vector:
    def __init__(self, py_list):
        self.size = len(py_list)
        # 这就是魔法发生的地方！
        # 1. 定义 C 数组类型：一个包含 double 元素的、长度为 self.size 的数组
        ArrayType = ctypes.c_double * self.size
        # 2. 实例化这个 C 数组类型，并用 Python 列表的数据来初始化它
        #    *py_list 解包列表，将其元素作为参数传入
        self._c_array = ArrayType(*py_list)
        # 现在 self._c_array 就是一块 C 兼容的连续内存了！

    def __repr__(self):
        # 为了方便显示，我们把它变回 Python 列表
        py_list = [val for val in self._c_array]
        return f"Vector({py_list})"

    def __len__(self):
        return self.size

    def __add__(self, other):
        if not isinstance(other, Vector) or self.size != other.size:
            raise TypeError("Operands must be Vectors of the same size")
        
        # print("... [Python] Preparing for addition, calling C function ...")
        
        # 创建一个用于存放结果的空 Vector
        result = Vector([0.0] * self.size)
        
        # 调用 C 函数！
        # ctypes 会自动将 self._c_array 转换成 C 需要的 double* 指针
        lib.add_vectors(self._c_array, other._c_array, result._c_array, self.size)
        
        return result

    def __sub__(self, other):
        if not isinstance(other, Vector) or self.size != other.size:
            raise TypeError("Operands must be Vectors of the same size")

        # print("... [Python] Preparing for subtraction, calling C function ...")
        
        result = Vector([0.0] * self.size)
        
        # 调用 C 函数
        lib.subtract_vectors(self._c_array, other._c_array, result._c_array, self.size)
        
        return result
    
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

# --- 4. 使用我们自己的库！ ---
if __name__ == "__main__":
    print("Creating two vectors...")
    v1 = Vector([1.0, 2.0, 3.0, 4.0])
    v2 = Vector([5.0, 6.0, 7.0, 8.0])

    print("v1:", v1)
    print("v2:", v2)
    print("-" * 20)

    # 执行加法
    v_add = v1 + v2
    print("v1 + v2 =", v_add)
    print("-" * 20)

    # 执行减法
    v_sub = v1 - v2
    print("v1 - v2 =", v_sub)

    benchmark(Vector)