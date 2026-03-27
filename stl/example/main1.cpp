#include "../stl.h"

#include <filesystem>
#include <fmt/core.h>
#include <fstream>
#include <vector>

int main(int argc, char** argv) {
    std::string stl_file = "stl_file.stl";
    openstl::setAsciiOutputPrecision(10);
    openstl::serialize(std::vector<openstl::Triangle>(), stl_file, openstl::StlFormat::ASCII);
    std::vector<openstl::Triangle> triangles = {
            {{0.0f, 0.0f, 1.123456789f}, {0.0f, 0.0f, 0.0f}, {1.123456789f, 0.0f, 0.0f}, {0.0f, 1.123456789f, 0.0f}, 0},
            {{0.0f, 0.0f, 1.123456789f}, {1.123456789f, 1.123456789f, 0.0f}, {1.123456789f, 0.0f, 0.0f}, {0.0f, 1.123456789f, 0.0f}, 0}
    };
    size_t n_triangles = openstl::appendStlFile(stl_file, triangles);
    return 1;
}