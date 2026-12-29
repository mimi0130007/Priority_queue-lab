#pragma once

#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace pq_lab {

class HeapFile {
public:
    // 读取文件，成功后把数据写入 a。
    template <typename T>
    static bool load(const std::string& path, std::vector<T>& a);

    // 把数组 a 保存到文件。
    template <typename T>
    static bool save(const std::string& path, const std::vector<T>& a);
};

template <typename T>
bool HeapFile::load(const std::string& path, std::vector<T>& a) {
    //  打开输入文件。
    std::ifstream fin(path);
    if (!fin) {
        std::cout << "无法打开文件：" << path << '\n';
        return false;
    }

    //  读取元素个数。
    int n = 0;
    if (!(fin >> n) || n < 0) {
        std::cout << "元素个数应为非负整数：" << path << '\n';
        return false;
    }

    // 先读到临时数组，全部成功后再更新 a。
    std::vector<T> data;
    for (int i = 0; i < n; ++i) {
        T x{};
        if (!(fin >> x)) {
            std::cout << "第 " << i + 1 << " 个元素缺失或格式错误："
                      << path << '\n';
            return false;
        }

        data.resize(i + 1);
        data[i] = x;
    }

    //  检查文件里是否还有多余内容。
    std::string extra;
    if (fin >> extra) {
        std::cout << "读完 " << n << " 个元素后还有多余内容："
                  << path << '\n';
        return false;
    }

    if (!fin.eof() || fin.bad()) {
        std::cout << "文件读取失败：" << path << '\n';
        return false;
    }
    a = data;
    return true;
}

template <typename T>
bool HeapFile::save(const std::string& path, const std::vector<T>& a) {
    //  load() 用 int 读取元素个数，因此保存前检查数量范围。
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        std::cout << "元素个数超过文件格式支持的范围：" << path << '\n';
        return false;
    }

    // 打开输出文件。
    std::ofstream fout(path);
    if (!fout) {
        std::cout << "无法打开输出文件：" << path << '\n';
        return false;
    }

    //  保存小数时，保留足够的有效数字。
    const int digits = std::numeric_limits<T>::max_digits10;
    if (digits > 0) {
        fout.precision(digits);
    }

    // 先写元素个数，再逐个写入元素。
    fout << a.size() << '\n';
    for (const T& x : a) {
        fout << x << '\n';
    }
    // 关闭文件后，检查写入是否成功。
    fout.close();
    if (fout.fail()) {
        std::cout << "文件写入失败：" << path << '\n';
        return false;
    }
    return true;
}

}  