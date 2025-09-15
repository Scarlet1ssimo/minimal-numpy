// vector_pybind.cpp
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>      // 自动转换 STL 容器 (如 std::vector)
#include <pybind11/operators.h> // 绑定操作符 (如 +,-)
#include <vector>
#include <string>
#include <sstream> // 用于 to_string

namespace py = pybind11;

// --- 1. 这是我们的核心 C++ 向量类 ---
//    它是一个纯粹的 C++ 类，不依赖任何 Python 的东西。
//    使用 std::vector 来自动管理内存，安全又方便！
class Vector {
public:
    // 构造函数：接受一个 std::vector<double>
    Vector(const std::vector<double> &data) : data_(data) {}

    // 获取大小
    size_t size() const {
        return data_.size();
    }

    // 获取元素的接口
    double get_item(size_t index) const {
        if (index >= size()) {
            throw py::index_error("Vector index out of range");
        }
        return data_[index];
    }
    
    // 字符串表示
    std::string to_string() const {
        std::stringstream ss;
        ss << "Vector([";
        for (size_t i = 0; i < size(); ++i) {
            ss << data_[i] << (i == size() - 1 ? "" : ", ");
        }
        ss << "])";
        return ss.str();
    }

    // C++ 的友元函数来实现加法
    friend Vector operator+(const Vector& v1, const Vector& v2) {
        if (v1.size() != v2.size()) {
            throw std::runtime_error("Vectors must have the same size to add");
        }
        size_t size = v1.size();
        std::vector<double> result_data(size);
        for (size_t i = 0; i < size; ++i) {
            result_data[i]=v1.data_[i] + v2.data_[i];
        }
        return Vector(result_data);
    }
    
    // C++ 的友元函数来实现减法
    friend Vector operator-(const Vector& v1, const Vector& v2) {
        if (v1.size() != v2.size()) {
            throw std::runtime_error("Vectors must have the same size to subtract");
        }
        size_t size = v1.size();
        std::vector<double> result_data(size);
        for (size_t i = 0; i < size; ++i) {
            result_data[i]=v1.data_[i] - v2.data_[i];
        }
        return Vector(result_data);
    }


private:
    std::vector<double> data_;
};


// --- 2. 这是 Pybind11 的绑定代码 ---
//    这个宏创建了一个函数，当 Python import 这个模块时会被调用
PYBIND11_MODULE(minimal_numpy, m) {
    m.doc() = "A minimal vector library using Pybind11"; // Optional module docstring

    // py::class_<Vector> 创建了一个绑定，将 C++ 的 Vector 类暴露为 Python 的类
    py::class_<Vector>(m, "Vector")
        // .def(py::init<...>): 绑定构造函数
        // 这里是 Pybind11 最神奇的地方之一：它自动知道如何将 Python 的列表
        // (list of numbers) 转换为 C++ 的 std::vector<double>！
        .def(py::init<const std::vector<double> &>())

        // 绑定操作符：这行代码就替代了 C API 中复杂的 PyNumberMethods 结构体
        .def(py::self + py::self)
        .def(py::self - py::self)

        // 绑定 __repr__ 和 __len__ 等 Python 的魔法方法
        .def("__repr__", &Vector::to_string)
        .def("__len__", &Vector::size)
        
        // 绑定一个普通的成员函数，让我们可以通过索引访问
        .def("__getitem__", &Vector::get_item);
}