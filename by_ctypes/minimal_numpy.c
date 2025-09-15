// vector_ops.c

// C 语言没有内置的布尔类型，但为了清晰，我们可以这样定义
#include <stdbool.h> 

/*
 * 函数功能：对两个 double 类型的向量进行逐元素相加
 * a: 指向第一个输入向量的指针
 * b: 指向第二个输入向量的指针
 * result: 指向用于存储结果的向量的指针
 * size: 向量的长度
 */
void add_vectors(double* a, double* b, double* result, int size) {
    for (int i = 0; i < size; i++) {
        result[i] = a[i] + b[i];
    }
}

/*
 * 函数功能：对两个 double 类型的向量进行逐元素相减
 * a: 指向第一个输入向量的指针
 * b: 指向第二个输入向量的指针
 * result: 指向用于存储结果的向量的指针
 * size: 向量的长度
 */
void subtract_vectors(double* a, double* b, double* result, int size) {
    for (int i = 0; i < size; i++) {
        result[i] = a[i] - b[i];
    }
}