# OpenSTL - Single Header STL Library

OpenSTL 是一个轻量级的单头文件 C++ 库，用于读写 STL（Stereolithography）3D 模型文件。支持 ASCII 和二进制两种格式，并提供额外的几何处理工具。

## 特性

- **单头文件**: 只需包含 `stl.h`，无需复杂的构建配置
- **双格式支持**: 同时支持 ASCII 和二进制 STL 格式
- **自动格式检测**: 自动识别输入文件的格式
- **零依赖**: 仅使用 C++ 标准库
- **类型安全**: 使用模板支持各种容器类型
- **安全处理**: 内置缓冲区溢出保护和文件完整性检查

## 数据结构

### Vec3
3D 向量，用于表示顶点和法线。

```cpp
struct Vec3 {
    float x, y, z;
};
```

### Triangle
三角形，包含法线和三个顶点。

```cpp
struct Triangle {
    Vec3 normal, v0, v1, v2;
    uint16_t attribute_byte_count;
};
```

### Face
面的索引表示，存储三个顶点在顶点数组中的索引。

```cpp
using Face = std::array<size_t, 3>;
```

## 快速开始

### 包含头文件

```cpp
#include "stl.h"
```

### 读取 STL 文件

```cpp
#include <fstream>
#include "stl.h"

// 读取二进制 STL
std::ifstream file("model.stl", std::ios::binary);
auto triangles = openstl::deserializeStl(file);

// triangles 是 std::vector<openstl::Triangle>
std::cout << "Loaded " << triangles.size() << " triangles\n";
```

### 写入 STL 文件

```cpp
#include <fstream>
#include "stl.h"

// 准备三角形数据
std::vector<openstl::Triangle> triangles = {
    {{0, 0, 1}, {0, 0, 0}, {1, 0, 0}, {0, 1, 0}, 0}
};

// 写入二进制格式
std::ofstream file("output.stl", std::ios::binary);
openstl::serialize(triangles, file, openstl::StlFormat::Binary);
```

## API 参考

### 序列化（写入）

#### `serializeAsciiStl(triangles, stream)`
将三角形序列化为 ASCII STL 格式。

```cpp
template<typename Stream, typename Container>
void serializeAsciiStl(const Container& triangles, Stream& stream);
```

**参数:**
- `triangles` - 三角形容器
- `stream` - 输出流（可以是 `std::ofstream` 或 `std::stringstream`）

#### `serializeBinaryStl(triangles, stream)`
将三角形序列化为二进制 STL 格式。

```cpp
template<typename Stream, typename Container>
void serializeBinaryStl(const Container& triangles, Stream& stream);
```

#### `serialize(triangles, stream, format)`
根据指定格式序列化三角形。

```cpp
template<typename Stream, typename Container>
void serialize(const Container& triangles, Stream& stream, StlFormat format);
```

**枚举值:**
- `StlFormat::ASCII` - ASCII 格式
- `StlFormat::Binary` - 二进制格式

### 反序列化（读取）

#### `deserializeStl(stream)`
自动检测格式并反序列化 STL 文件。

```cpp
template<typename Stream>
std::vector<Triangle> deserializeStl(Stream& stream);
```

#### `deserializeAsciiStl(stream, max_triangles)`
反序列化 ASCII 格式 STL 文件。

```cpp
template<typename Stream>
std::vector<Triangle> deserializeAsciiStl(
    Stream& stream,
    std::size_t max_triangles = std::numeric_limits<std::size_t>::max()
);
```

#### `deserializeBinaryStl(stream)`
反序列化二进制格式 STL 文件。

```cpp
template<typename Stream>
std::vector<Triangle> deserializeBinaryStl(Stream& stream);
```

### 转换工具

#### `convertToVerticesAndFaces(triangles)`
将三角形数组转换为顶点和面索引。

```cpp
template<typename Container>
std::tuple<std::vector<Vec3>, std::vector<Face>> 
convertToVerticesAndFaces(const Container& triangles);
```

**返回:**
- `std::vector<Vec3>` - 不重复的顶点列表
- `std::vector<Face>` - 面索引数组

**示例:**
```cpp
auto [vertices, faces] = openstl::convertToVerticesAndFaces(triangles);
std::cout << "Unique vertices: " << vertices.size() << "\n";
std::cout << "Faces: " << faces.size() << "\n";
```

#### `convertToTriangles(vertices, faces)`
将顶点和面索引转换回三角形数组。

```cpp
template<typename ContainerA, typename ContainerB>
std::vector<Triangle> convertToTriangles(
    const ContainerA& vertices, 
    const ContainerB& faces
);
```

#### `findInverseMap(triangles)`
建立顶点索引映射（顶点 -> 包含该顶点的面）。

```cpp
template<typename Container>
std::unordered_map<Vec3, std::vector<size_t>, Vec3Hash> 
findInverseMap(const Container& triangles);
```

### 拓扑工具

#### `DisjointSet`
并查集数据结构，用于管理连通分量。

```cpp
openstl::DisjointSet ds(100);  // 创建包含100个元素的并查集
ds.unite(0, 1);                // 合并元素0和1
ds.unite(2, 3);
bool connected = ds.connected(0, 1);  // true
```

**方法:**
- `find(x)` - 查找元素 x 的根
- `unite(x, y)` - 合并元素 x 和 y
- `connected(x, y)` - 检查 x 和 y 是否连通

#### `findConnectedComponents(vertices, faces)`
查找网格的连通分量。

```cpp
template<typename ContainerA, typename ContainerB>
std::vector<std::vector<Face>> findConnectedComponents(
    const ContainerA& vertices, 
    const ContainerB& faces
);
```

**返回:** 每个连通分量包含的面数组

**示例:**
```cpp
auto components = openstl::findConnectedComponents(vertices, faces);
std::cout << "Found " << components.size() << " connected components\n";
for (size_t i = 0; i < components.size(); ++i) {
    std::cout << "Component " << i << ": " 
              << components[i].size() << " faces\n";
}
```

## 安全选项

### 缓冲区溢出保护

默认启用缓冲区溢出安全检查。可以手动控制：

```cpp
// 禁用安全检查（不推荐）
openstl::activateOverflowSafety() = false;

// 启用安全检查（默认）
openstl::activateOverflowSafety() = true;
```

### 三角形数量限制

默认限制最大三角形数量为 1,000,000，防止内存溢出攻击。

```cpp
#define MAX_TRIANGLES 1000000  // 可在编译时修改
```

## 完整示例

```cpp
#include <iostream>
#include <fstream>
#include "stl.h"

int main() {
    // 读取 STL 文件
    std::ifstream input("input.stl", std::ios::binary);
    if (!input) {
        std::cerr << "Failed to open input file\n";
        return 1;
    }
    
    auto triangles = openstl::deserializeStl(input);
    std::cout << "Loaded " << triangles.size() << " triangles\n";
    
    // 转换为顶点+面格式（去重顶点）
    auto [vertices, faces] = openstl::convertToVerticesAndFaces(triangles);
    std::cout << "Unique vertices: " << vertices.size() << "\n";
    
    // 查找连通分量
    auto components = openstl::findConnectedComponents(vertices, faces);
    std::cout << "Connected components: " << components.size() << "\n";
    
    // 转换回三角形并保存
    auto processed = openstl::convertToTriangles(vertices, faces);
    std::ofstream output("output.stl", std::ios::binary);
    openstl::serialize(processed, output, openstl::StlFormat::Binary);
    
    return 0;
}
```

## 编译

```bash
g++ -std=c++17 -O2 -o myapp main.cpp
```

## 支持的 STL 格式

### ASCII 格式
```
solid name
facet normal nx ny nz
  outer loop
    vertex x y z
    vertex x y z
    vertex x y z
  endloop
endfacet
endsolid name
```

### 二进制格式
- 80 字节头部（注释）
- 4 字节三角形数量
- 每个三角形 50 字节（12字节法线 + 36字节顶点 + 2字节属性）

## 许可证

MIT License
Copyright (c) 2024 Innoptech

## GitHub

https://github.com/Innoptech/OpenSTL
