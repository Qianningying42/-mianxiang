#ifndef MYARRAY_H
#define MYARRAY_H

class MyArray {
private:
	int* p;  // 数组指针
	int N;   // 元素个数

public:
	// 构造函数与析构函数
	MyArray();                          // 默认构造函数
	MyArray(int size = 0);              // 带默认参数的构造函数
	MyArray(const MyArray& other);      // 拷贝构造函数（深拷贝）
	~MyArray();                         // 析构函数

	// 合并两个数组
	MyArray merge(const MyArray& other) const;

	// 四则运算
	MyArray add(const MyArray& other) const;
	MyArray subtract(const MyArray& other) const;
	MyArray multiply(const MyArray& other) const;
	MyArray divide(const MyArray& other) const;

	// 辅助函数（用于测试）
	int getSize() const { return N; }   // 获取数组长度
	int* getData() const { return p; }  // 获取数组指针
	void setData(int index, int value); // 设置元素值
};
#endif