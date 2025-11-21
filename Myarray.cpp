#include "MyArray.h"
#include <cstring>
#include <stdexcept>

// 默认构造函数（创建空数组）
MyArray::MyArray() : p(nullptr), N(0) {}

// 带默认参数的构造函数（指定长度，默认值0）
MyArray::MyArray(int size) : N(size) {
	if (size < 0) {
		throw std::invalid_argument("数组长度不能为负数");
	}
	p = (size == 0) ? nullptr : new int[size]();  // 初始化为0
}

// 拷贝构造函数（深拷贝）
MyArray::MyArray(const MyArray& other) : N(other.N) {
	p = (N == 0) ? nullptr : new int[N];
	memcpy(p, other.p, N * sizeof(int));  // 复制元素
}

// 析构函数（释放动态内存）
MyArray::~MyArray() {
	delete[] p;
	p = nullptr;  // 避免野指针
	N = 0;
}

// 合并两个数组
MyArray MyArray::merge(const MyArray& other) const {
	MyArray result(N + other.N);  // 新数组长度为两者之和
	if (N > 0) {
		memcpy(result.p, p, N * sizeof(int));  // 复制当前数组元素
	}
	if (other.N > 0) {
		memcpy(result.p + N, other.p, other.N * sizeof(int));  // 复制另一个数组元素
	}
	return result;
}

// 加法运算（按元素对应相加，长度不足补0）
MyArray MyArray::add(const MyArray& other) const {
	int maxSize = (N > other.N) ? N : other.N;
	MyArray result(maxSize);
	for (int i = 0; i < maxSize; ++i) {
		int a = (i < N) ? p[i] : 0;
		int b = (i < other.N) ? other.p[i] : 0;
		result.p[i] = a + b;
	}
	return result;
}

// 减法运算（按元素对应相减，长度不足补0）
MyArray MyArray::subtract(const MyArray& other) const {
	int maxSize = (N > other.N) ? N : other.N;
	MyArray result(maxSize);
	for (int i = 0; i < maxSize; ++i) {
		int a = (i < N) ? p[i] : 0;
		int b = (i < other.N) ? other.p[i] : 0;
		result.p[i] = a - b;
	}
	return result;
}

// 乘法运算（按元素对应相乘，长度不足补0）
MyArray MyArray::multiply(const MyArray& other) const {
	int maxSize = (N > other.N) ? N : other.N;
	MyArray result(maxSize);
	for (int i = 0; i < maxSize; ++i) {
		int a = (i < N) ? p[i] : 0;
		int b = (i < other.N) ? other.p[i] : 0;
		result.p[i] = a * b;
	}
	return result;
}

// 除法运算（按元素对应相除，长度不足补0，避免除0）
MyArray MyArray::divide(const MyArray& other) const {
	int maxSize = (N > other.N) ? N : other.N;
	MyArray result(maxSize);
	for (int i = 0; i < maxSize; ++i) {
		int a = (i < N) ? p[i] : 0;
		int b = (i < other.N) ? other.p[i] : 0;
		if (b == 0) {
			throw std::invalid_argument("除法运算：除数不能为0");
		}
		result.p[i] = a / b;  // 整数除法
	}
	return result;
}

// 设置指定索引的元素值
void MyArray::setData(int index, int value) {
	if (index < 0 || index >= N) {
		throw std::out_of_range("索引超出数组范围");
	}
	p[index] = value;
}
#include "MyArray.h"
#include <iostream>

// 打印数组内容的辅助函数
void printArray(const MyArray& arr, const std::string& name) {
	std::cout << name << " (长度=" << arr.getSize() << "): ";
	int* data = arr.getData();
	for (int i = 0; i < arr.getSize(); ++i) {
		std::cout << data[i] << " ";
	}
	std::cout << std::endl;
}

int main() {
	try {
		// 测试构造函数
		MyArray arr1(3);  // 长度为3的数组
		arr1.setData(0, 6);
		arr1.setData(1, 8);
		arr1.setData(2, 1);
		printArray(arr1, "arr1");

		MyArray arr2(3);  // 长度为2的数组
		arr2.setData(0, 6);
		arr2.setData(1, 8);
		arr2.setData(2, 1);

		printArray(arr2, "arr2");

		// 测试拷贝构造函数
		MyArray arr3(arr1);  // 拷贝arr1
		printArray(arr3, "arr3(拷贝arr1)");

		// 测试合并功能
		MyArray merged = arr1.merge(arr2);
		printArray(merged, "合并arr1和arr2");

		// 测试四则运算
		MyArray sum = arr1.add(arr2);
		printArray(sum, "arr1 + arr2");

		MyArray diff = arr1.subtract(arr2);
		printArray(diff, "arr1 - arr2");

		MyArray product = arr1.multiply(arr2);
		printArray(product, "arr1 * arr2");

		MyArray quotient = arr1.divide(arr2);
		printArray(quotient, "arr1 / arr2");

	}
	catch (const std::exception& e) {
		std::cerr << "错误：" << e.what() << std::endl;
		return 1;
	}

	return 0;
}