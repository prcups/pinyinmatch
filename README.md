# pinyinmatch

一个基于 Qt 和 libpinyin 的拼音匹配实现，支持首字母、全拼、汉字混合及多音字匹配。

## 构建

需要 Qt 6、libpinyin、pkg-config、CMake 3.16+ 和支持 C++17 的编译器。

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

`GetPinyins(QChar)` 针对单个汉字实时查询系统 libpinyin 词库；项目不再维护或预加载独立拼音表。
